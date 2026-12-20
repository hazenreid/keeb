# 참신세벌식 (Atreus)

Modern-Hangul adaptation of [참신세벌식 v18](https://doc9107.tistory.com/67)
by 공빈 (소유), cross-checked against the public layout and combination tables
in [Online HanGeul IME](https://github.com/pat-al/Online-HanGeul-IME).

## Setup

Build as usual with `bin/build.sh` and flash the resulting Atreus HEX using your
normal QMK flashing procedure. The firmware starts in English mode.
Select **standard Korean 두벌식** and your English input source on the host.
On macOS, leave Ctrl+Space configured to switch to the previous input source.
Other systems can override `CHAM_LANG_KEY` in `keymap/config.h` to the host's
actual Korean input-source shortcut (not a Unicode input method).

- **LANG**: inner left key on the bottom row. Toggles the firmware layer and
  sends the host language shortcut.
- **SYNC**: inner right key on the bottom row. Toggles the firmware layer ONLY,
  without sending anything to the host. Use it if the OS and keyboard modes
  disagree (e.g. after reconnecting, switching input source with the mouse,
  or switching to a different app with a different input source).
  It also resets the firmware's pending composition.
- Existing English letter positions, Space, layer modifiers, LOWER, RAISE and
  ADJUST bindings remain unchanged. The old English LANG position is now
  unassigned. English ^ and @ stay where they were; in Hangul they are on the
  two inner keys in the third row (left ^, right @).
- Ctrl/Alt/GUI + a Hangul-position key sends its original English keycode
  (matching existing physical shortcut locations).
- Shift+Backspace remains Delete. Ordinary Backspace undoes the last physical
  composition step; when nothing is tracked it becomes normal host Backspace.
  Holding Backspace repeats.

## Hangul positions

The following table uses **physical positions**, not the custom English labels.
For the left side, entries are vowel / final. On the right, entries are initial;
parentheses denote a compound-vowel prefix.

```
  ㅠ/ㅆ  ㅢ/ㄹ  ㅔ/ㄱ  ㅜ/ㅌ  ㅕ/ㅊ       ㅊ      ㅁ      ㄷ      ㄹ(ㅗ)  ㅌ
  ㅛ/ㅁ  ㅐ/ㄴ  ㅣ/ㅇ  ㅏ/ㄷ  ㅗ/ㅍ       ㅎ      ㅇ      ㄱ      SPACE  ㅂ
  ㅖ/ㅂ  ㅒ/ㅅ  ㅡ/ㅎ  ㅓ/ㅈ  ㅑ/ㅋ  ^ @  ㅈ      ㄴ      ㅅ      .(ㅜ)  ㅍ
  GUI    ALT    CTRL   SHIFT  LOWER LANG SYNC RAISE SHIFT  CTRL   ALT    GUI
```

The original QWERTY L position (initial ㅅ) is now Space; initial ㅅ is moved to
the original comma position (English K on this Atreus).

- Press an initial first, then a vowel, then a left-hand key for a final.
- The physical B position gives ㅑ after an initial, otherwise initial ㅋ.
- For ㅘ/ㅙ/ㅚ, use the right-hand ㄹ/ㅗ prefix then the corresponding left vowel
  after the initial. For ㅝ/ㅞ/ㅟ, use the right-hand ./ㅜ prefix instead.
- Native tense initials: ㅇ+ㄱ=ㄲ, ㅇ+ㄷ=ㄸ, ㅇ+ㅂ=ㅃ, ㅇ+ㅅ=ㅆ, ㄱ+ㅅ=ㅉ.
  Repeated standard initials also work.
- Standard compound finals and the v18 convenience combinations are supported
  (e.g. ㄱ+ㅂ=ㅋ, ㄱ+ㅁ=ㄲ, ㄴ+ㅇ=ㄶ). Shift + physical B after a vowel is
  also final ㅋ.
- This adaptation implements **modern Hangul**. The original v18 shifted
  Unicode punctuation and archaic jamo are not emulated; use existing symbol
  layers for punctuation.

## How the firmware works / limits

The firmware sends normal HID keycodes to the host's standard 두벌식 IME.
It does not send Unicode or install an IME. Most normal syllables are emitted
incrementally. An initial after an existing syllable is briefly buffered until
the following vowel so it cannot become an unintended final consonant.
Alternative combinations replace the last composing two-set keystroke(s)
using Backspace. Standalone jamo boundaries may use Space then Backspace to
commit the preceding jamo without leaving a space. This is meant for normal
text-entry fields; suggestions, autocorrection, terminal IME handling, or
applications that handle Space/Backspace specially may behave differently.

The firmware cannot read the host's IME composition or input source. Finish a
syllable before changing focus, moving the cursor externally, or switching
input sources. If state gets out of sync, use the SYNC key to align the mode
and clear the pending state. Dynamic macros should be recorded and played in
the same input mode. Hangul letter keys are tapped by firmware and do not
auto-repeat like ordinary English keys.

The original shifted symbol key positions are preserved on the RAISE layer;
the v18 special symbol layer itself isn't implemented. This layout is the
regular three-row v18 variant, not 참신세벌식 D (which uses number-row keys).

## Test

From repository root:

```sh
cc -std=c11 -Wall -Wextra -Werror tests/cham_test.c -o /tmp/cham-test
/tmp/cham-test
```

The test checks all 11,172 modern syllables, adjacent syllable sequences, v18
convenience finals, standalone inputs, and Backspace. It simulates the
canonical two-set keystroke stream, not a real OS IME. Flash and test in a
plain text editor before relying on it for real work.

## taja practice mode

Use the paired taja version that supports `--lang cham`. **Tap RAISE, then
SYNC** to enter/leave the raw-position practice layer. Entering from Hangul
switches the host to English via the normal language shortcut; entering from
English does not switch the host. Leaving returns to normal English. LANG
leaves practice and switches to normal Hangul; SYNC alone exits to English
without switching the host.

All 29 Hangul positions send ordinary unmodified QWERTY position keycodes
(`qwertyuiop`, `asdfghjk ;`, `zxcvbnm,./`), with the same physical Space,
navigation and symbol layers. The terminal must use a US/QWERTY English input
source; the practice mode does not use the Hangul composer. This prevents
synthetic conversions from distorting per-key timings. The physical right
semicolon, comma, period, and slash are raw identifiers, not the letters
printed on the custom English layout. Escape via LOWER to exit taja.
