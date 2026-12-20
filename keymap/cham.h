// Modern Hangul input core for the Atreus adaptation of 참신세벌식 v18.
// Layout and combination reference: https://doc9107.tistory.com/67
// Cross-check: https://github.com/pat-al/Online-HanGeul-IME (Sin3-Cham).
// The output is standard two-set QWERTY keystrokes, not Unicode injection.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#ifdef __AVR__
#include <avr/pgmspace.h>
#define CHAM_FLASH PROGMEM
#define CHAM_READ(p) pgm_read_byte(p)
#else
#define CHAM_FLASH
#define CHAM_READ(p) (*(p))
#endif

// Vowels and finals use the modern Unicode ordering, plus 1 for vowels.
// An initial is stored as its single two-set ASCII key ('R' = Shift+R).
enum {
    V_NONE, V_A, V_AE, V_YA, V_YAE, V_EO, V_E, V_YEO, V_YE,
    V_O, V_WA, V_WAE, V_OE, V_YO, V_U, V_WO, V_WE, V_WI,
    V_YU, V_EU, V_UI, V_I
};
enum {
    F_NONE, F_G, F_GG, F_GS, F_N, F_NJ, F_NH, F_D, F_L, F_LG,
    F_LM, F_LB, F_LS, F_LT, F_LP, F_LH, F_M, F_B, F_BS,
    F_S, F_SS, F_NG, F_J, F_CH, F_K, F_T, F_P, F_H
};

typedef struct {
    char pending, pending_first, lead;
    uint8_t vowel, final, prev_vowel, prev_final;
    bool visible, active, aux;
} cham_t;

// Implemented by the QMK adapter (or the host-side unit test).
static void cham_emit(char key);

static const char cham_vkeys[][2] CHAM_FLASH = {
    {0,0}, {'k',0}, {'o',0}, {'i',0}, {'O',0}, {'j',0}, {'p',0},
    {'u',0}, {'P',0}, {'h',0}, {'h','k'}, {'h','o'}, {'h','l'},
    {'y',0}, {'n',0}, {'n','j'}, {'n','p'}, {'n','l'}, {'b',0},
    {'m',0}, {'m','l'}, {'l',0}
};
static const char cham_fkeys[][2] CHAM_FLASH = {
    {0,0}, {'r',0}, {'R',0}, {'r','t'}, {'s',0}, {'s','w'}, {'s','g'},
    {'e',0}, {'f',0}, {'f','r'}, {'f','a'}, {'f','q'}, {'f','t'},
    {'f','x'}, {'f','v'}, {'f','g'}, {'a',0}, {'q',0}, {'q','t'},
    {'t',0}, {'T',0}, {'d',0}, {'w',0}, {'c',0}, {'z',0},
    {'x',0}, {'v',0}, {'g',0}
};
static void cham_replace(const char table[][2], uint8_t old, uint8_t next) {
    char a0 = CHAM_READ(&table[old][0]), a1 = CHAM_READ(&table[old][1]);
    char b0 = CHAM_READ(&table[next][0]), b1 = CHAM_READ(&table[next][1]);
    if (a0 == b0) {
        if (a1 != b1) {
            if (a1) cham_emit('\b');
            if (b1) cham_emit(b1);
        }
        return;
    }
    if (a1) cham_emit('\b');
    if (a0) cham_emit('\b');
    if (b0) cham_emit(b0);
    if (b1) cham_emit(b1);
}
static void cham_reset(cham_t *s) { memset(s, 0, sizeof(*s)); }

// Ordinary syllable-to-syllable typing uses native two-set composition.
// Only incomplete/standalone jamo require an explicit boundary.
static void cham_commit_incomplete(cham_t *s) {
    if (s->active) {
        cham_emit(' ');
        cham_emit('\b');
    }
    s->active = false;
    s->lead = 0;
    s->vowel = s->final = s->prev_vowel = s->prev_final = 0;
    s->aux = false;
}
static void cham_flush_onset(cham_t *s) {
    if (!s->pending) return;
    if (!s->visible) {
        cham_commit_incomplete(s);
        cham_emit(s->pending);
    }
    s->pending = s->pending_first = 0;
    s->visible = false;
    s->active = true;
}
static void cham_finish(cham_t *s) {
    cham_flush_onset(s);
    cham_reset(s);
}
static char cham_double(char a, char b) {
    if ((a == 'd' && b == 'r') || (a == 'r' && b == 'r')) return 'R'; // ㅇㄱ / ㄱㄱ
    if ((a == 'd' && b == 'e') || (a == 'e' && b == 'e')) return 'E';
    if ((a == 'd' && b == 'q') || (a == 'q' && b == 'q')) return 'Q';
    if ((a == 'd' && b == 't') || (a == 't' && b == 't')) return 'T';
    if ((a == 'r' && b == 't') || (a == 'w' && b == 'w')) return 'W';
    return 0;
}
static void cham_onset(cham_t *s, char c) {
    if (s->pending) {
        char combined = cham_double(s->pending, c);
        if (combined) {
            s->pending_first = s->pending;
            s->pending = combined;
            if (s->visible) {
                cham_emit('\b');
                cham_emit(combined);
            }
            return;
        }
        cham_flush_onset(s);
    }
    s->pending = c;
    s->pending_first = 0;
    s->visible = !s->active;
    // A leading consonant is shown immediately at the start of a word.
    // After an existing syllable, defer it until the vowel arrives: this
    // prevents the host from mistaking it for the preceding final consonant.
    if (s->visible) {
        cham_emit(c);
        s->active = true;
    }
}
static uint8_t cham_vcombine(uint8_t a, uint8_t b) {
    if (a == V_O) {
        if (b == V_A) return V_WA;
        if (b == V_AE) return V_WAE;
        if (b == V_I) return V_OE;
    }
    if (a == V_U) {
        if (b == V_EO) return V_WO;
        if (b == V_E) return V_WE;
        if (b == V_I) return V_WI;
    }
    if (a == V_EU && b == V_I) return V_UI;
    if (a == V_I && b == V_A) return V_YA;
    return V_NONE;
}
typedef struct { uint8_t a, b, result; } cham_pair_t;
// Standard pairs followed by v18 convenience pairs. Order matters.
static const cham_pair_t cham_pairs[] CHAM_FLASH = {
    {F_G,F_G,F_GG},{F_G,F_S,F_GS},{F_N,F_J,F_NJ},{F_N,F_H,F_NH},
    {F_L,F_G,F_LG},{F_L,F_M,F_LM},{F_L,F_B,F_LB},{F_L,F_S,F_LS},
    {F_L,F_T,F_LT},{F_L,F_P,F_LP},{F_L,F_H,F_LH},{F_B,F_S,F_BS},
    {F_S,F_S,F_SS},
    {F_G,F_M,F_GG},{F_G,F_SS,F_GS},{F_S,F_G,F_GS},
    {F_G,F_N,F_NJ},{F_J,F_N,F_NJ},
    {F_N,F_NG,F_NH},{F_NG,F_N,F_NH},{F_H,F_N,F_NH},
    {F_G,F_L,F_LG},{F_M,F_L,F_LM},
    {F_N,F_M,F_LB},{F_M,F_N,F_LB},{F_B,F_L,F_LB},
    {F_L,F_SS,F_LS},{F_SS,F_L,F_LS},
    {F_T,F_L,F_LT},{F_P,F_L,F_LP},
    {F_NG,F_L,F_LH},{F_L,F_NG,F_LH},{F_H,F_L,F_LH},{F_NG,F_M,F_LH},
    {F_S,F_B,F_BS},{F_G,F_B,F_K}
};
static uint8_t cham_fcombine(uint8_t a, uint8_t b) {
    for (uint8_t i = 0; i < sizeof(cham_pairs) / sizeof(cham_pairs[0]); ++i) {
        if (CHAM_READ(&cham_pairs[i].a) == a && CHAM_READ(&cham_pairs[i].b) == b)
            return CHAM_READ(&cham_pairs[i].result);
    }
    return F_NONE;
}
static void cham_vowel(cham_t *s, uint8_t v, bool aux) {
    if (s->pending) {
        char onset = s->pending;
        if (!s->visible) {
            if (s->active && !(s->lead && s->vowel)) cham_commit_incomplete(s);
            cham_emit(onset);
        }
        cham_reset(s);
        s->lead = onset;
    } else {
        // A vowel with no explicit initial must not steal the preceding coda.
        cham_commit_incomplete(s);
    }
    cham_replace(cham_vkeys, V_NONE, v);
    s->vowel = v;
    s->active = true;
    s->aux = aux;
}
static bool cham_add_vowel(cham_t *s, uint8_t v) {
    if (!s->pending && s->vowel && !s->final && (s->aux || !s->lead)) {
        uint8_t next = cham_vcombine(s->vowel, v);
        if (next) {
            s->prev_vowel = s->vowel;
            cham_replace(cham_vkeys, s->vowel, next);
            s->vowel = next;
            return true;
        }
    }
    return false;
}
static bool cham_add_final(cham_t *s, uint8_t f) {
    if (s->pending || !s->lead || !s->vowel) return false;
    uint8_t next = s->final ? cham_fcombine(s->final, f) : f;
    if (!next) return false;
    s->prev_final = s->final;
    cham_replace(cham_fkeys, s->final, next);
    s->final = next;
    return true;
}
static void cham_dual(cham_t *s, uint8_t v, uint8_t f) {
    if (cham_add_vowel(s, v) || cham_add_final(s, f)) return;
    cham_vowel(s, v, false);
}

// One call per physical key press, using logical source-position identifiers.
// keymap.c translates the mirrored physical layout to these original IDs.
// The logical comma ID represents initial ㅅ.
static void cham_key(cham_t *s, char pos, bool shift) {
    switch (pos) {
        case 'q': cham_dual(s,V_YU,F_SS); break;
        case 'w': cham_dual(s,V_UI,F_L); break;
        case 'e': cham_dual(s,V_E,F_G); break;
        case 'r': cham_dual(s,V_U,F_T); break;
        case 't': cham_dual(s,V_YEO,F_CH); break;
        case 'a': cham_dual(s,V_YO,F_M); break;
        case 's': cham_dual(s,V_AE,F_N); break;
        case 'd': cham_dual(s,V_I,F_NG); break;
        case 'f': cham_dual(s,V_A,F_D); break;
        case 'g': cham_dual(s,V_O,F_P); break;
        case 'z': cham_dual(s,V_YE,F_B); break;
        case 'x': cham_dual(s,V_YAE,F_S); break;
        case 'c': cham_dual(s,V_EU,F_H); break;
        case 'v': cham_dual(s,V_EO,F_J); break;
        case 'b':
            if (shift && !s->final && cham_add_final(s,F_K)) break;
            if (s->pending) cham_vowel(s,V_YA,false);
            else cham_onset(s,'z');
            break;
        case 'y': cham_onset(s,'c'); break;
        case 'u': cham_onset(s,'a'); break;
        case 'i': cham_onset(s,'e'); break;
        case 'o':
            if (s->pending) cham_vowel(s,V_O,true);
            else cham_onset(s,'f');
            break;
        case 'p': cham_onset(s,'x'); break;
        case 'h': cham_onset(s,'g'); break;
        case 'j': cham_onset(s,'d'); break;
        case 'k': cham_onset(s,'r'); break;
        case ';': cham_onset(s,'q'); break;
        case 'n': cham_onset(s,'w'); break;
        case 'm': cham_onset(s,'s'); break;
        case ',': cham_onset(s,'t'); break;
        case '.':
            if (s->pending) cham_vowel(s,V_U,true);
            else { cham_finish(s); cham_emit('.'); }
            break;
        case '/': cham_onset(s,'v'); break;
    }
}

// Undo one physical input step while there is a tracked composition.
// Return false when regular host backspace should be used.
static bool cham_backspace(cham_t *s) {
    if (s->pending) {
        if (s->visible) cham_emit('\b');
        if (s->pending_first) {
            s->pending = s->pending_first;
            s->pending_first = 0;
            if (s->visible) cham_emit(s->pending);
        } else {
            if (s->visible) cham_reset(s);
            else s->pending = s->pending_first = 0;
        }
        return true;
    }
    if (s->final) {
        cham_replace(cham_fkeys, s->final, s->prev_final);
        s->final = s->prev_final;
        s->prev_final = F_NONE;
        return true;
    }
    if (s->vowel) {
        cham_replace(cham_vkeys, s->vowel, s->prev_vowel);
        s->vowel = s->prev_vowel;
        s->prev_vowel = V_NONE;
        if (!s->vowel) {
            char lead = s->lead;
            cham_reset(s);
            if (lead) {
                s->pending = lead;
                s->visible = s->active = true;
            }
        }
        return true;
    }
    cham_reset(s);
    return false;
}
