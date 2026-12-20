// Run: cc -std=c11 -Wall -Wextra -Werror tests/cham_test.c -o /tmp/cham-test && /tmp/cham-test
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "../keymap/cham.h"

static char output[512];
static size_t len;
static void cham_emit(char key) {
    // Model the two-set keystroke stream, with one composing stroke deleted
    // by each synthetic backspace. This is not an OS/IME integration test.
    if (key == '\b') {
        assert(len);
        output[--len] = 0;
    } else {
        assert(len + 1 < sizeof output);
        output[len++] = key;
        output[len] = 0;
    }
}
static void clear_output(void) { memset(output, 0, sizeof(output)); len = 0; }
static void type(cham_t *s, const char *positions) {
    while (*positions) {
        bool shift = *positions >= 'A' && *positions <= 'Z';
        cham_key(s, shift ? *positions + 'a' - 'A' : *positions, shift);
        ++positions;
    }
}
static void expect(const char *expected) {
    if (strcmp(output, expected)) {
        fprintf(stderr, "expected [%s], got [%s]\n", expected, output);
        abort();
    }
}
// Canonical logical source positions, independent expected two-set sequences.
static const char *initial_pos[] = {"k","jk","m","i","ji","o","u",";","j;",",","j,","j","n","k,","y","b","p","/","h"};
static const char *initial_two[] = {"r","R","s","e","E","f","a","q","Q","t","T","d","w","W","c","z","x","v","g"};
static const char *vowel_pos[] = {"f","s","b","x","v","e","t","z","g","of","os","od","a","r",".v",".e",".d","q","c","w","d"};
static const char *vowel_two[] = {"k","o","i","O","j","p","u","P","h","hk","ho","hl","y","n","nj","np","nl","b","m","ml","l"};
static const char *final_pos[] = {"","e","ea","ex","s","sv","sc","f","w","we","wa","wz","wx","wr","wg","wc","a","z","zx","x","q","d","v","t","ez","r","g","c"};
static const char *final_two[] = {"","r","R","rt","s","sw","sg","e","f","fr","fa","fq","ft","fx","fv","fg","a","q","qt","t","T","d","w","c","z","x","v","g"};

// Physical QWERTY positions for the new Atreus layer (Space at L).
// The rows must match the CH_* order in keymap.c. No extra center key is a letter.
static const char physical_grid[] = "qwertyuiopasdfghjkl;zxcvbnm,./";
static const char mirror_grid[] = "poiuyvrwex;,kjhgfd_a.nqm/ctbsz";
_Static_assert(sizeof physical_grid == sizeof mirror_grid, "grid size");
static const char *initial_mirror[] = {"d","fd","v","e","fe","w","r","a","fa","s","fs","f","x","ds","t",",","q","b","g"};
static const char *vowel_mirror[] = {"j",".",",","p","y","o","m","/","h","wj","w.","wk",";","u","zy","zo","zk","c","n","i","k"};
static const char *final_mirror[] = {"","o","o;","op",".",".y",".n","j","i","io","i;","i/","ip","iu","ih","in",";","/","/p","p","c","k","y","m","o/","u","h","n"};
static void type_mirror(cham_t *s, const char *positions) {
    while (*positions) {
        const char *p = strchr(physical_grid, *positions++);
        assert(p && mirror_grid[p - physical_grid] != '_');
        cham_key(s, mirror_grid[p - physical_grid], false);
    }
}
static void mirror_syllable(cham_t *s, int i, int v, int f) {
    type_mirror(s, initial_mirror[i]);
    type_mirror(s, vowel_mirror[v]);
    type_mirror(s, final_mirror[f]);
}

static void syllable(cham_t *s, int i, int v, int f) {
    type(s, initial_pos[i]);
    type(s, vowel_pos[v]);
    type(s, final_pos[f]);
}
static void syllable_expected(char *out, int i, int v, int f) {
    strcat(out, initial_two[i]);
    strcat(out, vowel_two[v]);
    strcat(out, final_two[f]);
}
int main(void) {
    cham_t s = {0};
    unsigned count = 0;
    for (int i=0; i<19; ++i) for (int v=0; v<21; ++v) for (int f=0; f<28; ++f) {
        char expected[64] = "";
        cham_reset(&s); clear_output();
        syllable(&s,i,v,f);
        cham_finish(&s);
        syllable_expected(expected,i,v,f);
        expect(expected);
        // Same complete syllable through the newly mirrored physical positions.
        cham_reset(&s); clear_output();
        mirror_syllable(&s,i,v,f);
        cham_finish(&s);
        expect(expected);
        ++count;
        // Check a second syllable without a separator before and after each
        // of the 11,172 possible modern Hangul syllables.
        cham_reset(&s); clear_output(); expected[0]=0;
        syllable(&s, 0,0,1); // 각
        syllable(&s,i,v,f);
        syllable(&s, 0,0,0); // 가
        cham_finish(&s);
        syllable_expected(expected,0,0,1);
        syllable_expected(expected,i,v,f);
        syllable_expected(expected,0,0,0);
        expect(expected);
        cham_reset(&s); clear_output();
        mirror_syllable(&s,0,0,1);
        mirror_syllable(&s,i,v,f);
        mirror_syllable(&s,0,0,0);
        cham_finish(&s);
        expect(expected);
    }
    // All v18 final convenience pairs; standard two-set output after rewrite.
    struct { const char *pos, *out; } cases[] = {
        {"kfee","rkR"},{"kfea","rkR"},{"kfeq","rkrt"},{"kfxe","rkrt"},
        {"kfes","rksw"},{"kfvs","rksw"},{"kfsd","rksg"},
        {"kfds","rksg"},{"kfcs","rksg"},{"kfew","rkfr"},
        {"kfaw","rkfa"},{"kfsa","rkfq"},{"kfas","rkfq"},
        {"kfzw","rkfq"},{"kfwq","rkft"},{"kfqw","rkft"},
        {"kfrw","rkfx"},{"kfgw","rkfv"},{"kfdw","rkfg"},
        {"kfwd","rkfg"},{"kfcw","rkfg"},{"kfda","rkfg"},
        {"kfxz","rkqt"},{"kfez","rkz"},{"kfB","rkz"}
    };
    for (size_t i=0; i<sizeof(cases)/sizeof(cases[0]); ++i) {
        cham_reset(&s); clear_output(); type(&s, cases[i].pos);
        cham_finish(&s); expect(cases[i].out);
    }
    // Backspace: pending initial after prior vowel; compound initial;
    // alternative coda rewrite; single-key ㅢ; right-hand compound vowel.
    cham_reset(&s); clear_output(); type(&s,"kfj");
    expect("rk"); assert(cham_backspace(&s)); expect("rk");
    type(&s,"j,f"); expect("rkTk"); // 가싸
    assert(cham_backspace(&s)); expect("rkT");
    assert(cham_backspace(&s)); expect("rk");
    cham_reset(&s); clear_output(); type(&s,"jk");
    expect("R"); assert(cham_backspace(&s)); expect("d");
    assert(cham_backspace(&s)); expect("");
    cham_reset(&s); clear_output(); type(&s,"kfez");
    expect("rkz"); assert(cham_backspace(&s)); expect("rkr");
    assert(cham_backspace(&s)); expect("rk");
    assert(cham_backspace(&s)); expect("r");
    assert(cham_backspace(&s)); expect("");
    assert(!cham_backspace(&s));
    cham_reset(&s); clear_output(); type(&s,"jw");
    expect("dml"); assert(cham_backspace(&s)); expect("d");
    type(&s,".v"); expect("dnj"); assert(cham_backspace(&s)); expect("dn");
    assert(cham_backspace(&s)); expect("d");
    cham_reset(&s); clear_output(); type(&s,"kfj"); cham_finish(&s); expect("rkd");
    cham_reset(&s); clear_output(); type(&s,"kf."); expect("rk.");
    printf("PASS: %u syllables; original and mirrored positions, boundaries, convenience-pair and backspace tests\n", count);
}
