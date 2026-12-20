# 참신세벌식 (Atreus) — legacy firmware

> The current main keymap uses optimized native 두벌식 instead. See [HANGUL.md](HANGUL.md). The instructions below describe the archived Cham firmware at commit `1ef5356fbef40e0e51fffcc8fd6387141c6a09c0`, not the active keymap.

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

The new layout is mirrored and optimized, using **physical positions** rather
than the custom English labels. The left-hand group contains initial roles and
auxiliary compound-vowel prefixes; the right-hand group contains vowel/final
pairs. The infrequent ㅠ/ㅆ key is the only additional cross-hand exception.
The original ㅑ/ㅋ shared key remains shared.

```
  ㅌ  ㄹ/ㅗ  ㄷ  ㅁ  ㅊ        ㅓ/ㅈ  ㅜ/ㅌ  ㅢ/ㄹ  ㅔ/ㄱ  ㅒ/ㅅ
  ㅂ  ㅅ  ㄱ  ㅇ  ㅎ        ㅗ/ㅍ  ㅏ/ㄷ  ㅣ/ㅇ  SPACE  ㅛ/ㅁ
  ./ㅜ  ㅈ  ㅠ/ㅆ  ㄴ  ㅍ    ^ @    ㅡ/ㅎ  ㅕ/ㅊ  ㅑ/ㅋ  ㅐ/ㄴ  ㅖ/ㅂ
  GUI ALT CTRL SHIFT LOWER LANG SYNC RAISE SHIFT CTRL ALT GUI
```

Space remains at physical QWERTY L. Initial ㅅ is at physical S and ㅠ/ㅆ at
physical C. Both center symbol keys (^ and @) stay in their previous places.
No new modifier, layer or extra physical key is needed for canonical modern
syllables.

- Press an initial first, then a vowel, then a vowel/final key for a final.
- The physical comma position gives ㅑ after an initial, otherwise initial ㅋ.
- For ㅘ/ㅙ/ㅚ, use the left-hand ㄹ/ㅗ prefix then the corresponding right vowel
  after the initial. For ㅝ/ㅞ/ㅟ, use the left-hand ./ㅜ prefix instead.
- Native tense initials: ㅇ+ㄱ=ㄲ, ㅇ+ㄷ=ㄸ, ㅇ+ㅂ=ㅃ, ㅇ+ㅅ=ㅆ, ㄱ+ㅅ=ㅉ.
  Repeated standard initials also work.
- Standard compound finals and the v18 convenience combinations are supported
  (e.g. ㄱ+ㅂ=ㅋ, ㄱ+ㅁ=ㄲ, ㄴ+ㅇ=ㄶ). Shift + physical comma after a vowel is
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
python3 tests/check_cham_layout.py
# Optional cross-repository check:
python3 tests/check_cham_layout.py /path/to/taja/src/cham.rs
```

The test checks all 11,172 modern syllables through both source and mirrored physical paths, adjacent syllable sequences, v18
convenience finals, standalone inputs, and Backspace. It simulates the
canonical two-set keystroke stream, not a real OS IME. Flash and test in a
plain text editor before relying on it for real work.

## taja practice mode

Use the paired taja main version that supports the mirrored `--lang cham` layout. **Tap RAISE, then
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
printed on the custom English layout. The same raw layer works with the new
mirrored taja mapping; its practice profile is stored separately from the old layout. Escape via LOWER to exit taja.
