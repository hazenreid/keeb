# Atreus optimized 두벌식

The active Korean layer sends native standard two-set HID letters; the host's
normal Korean 두벌식 input method does the composition. No firmware Hangul
composer, synthetic Backspace, or Unicode input method is required.

## Physical layout

```
  ㅡ  ㅕ  ㅓ  ㄴ  ^        ㅊ  ㅁ  ㅋ  ㅅ  ㅗ
  ㅎ  ㅏ  ㄷ  ㅣ  LANG     ㄹ  ㅇ  ㄱ  SPACE ㅈ
  ㅜ  ㅔ  ㅛ  ㅐ  @   · ·  ㅍ  ㅂ  ㅌ  ㅠ  ㅑ
```

The two extra center keys remain unused. Space, ^, and @ are at the same
physical positions in both English and Korean. LANG is restored to physical
QWERTY G (left inner home column); SYNC is the inner right bottom key.
Shift forms the usual tense consonants and ㅒ/ㅖ; compound vowels and finals
are ordinary native two-set sequences.

The fixed-position optimization uses 5,476 Korean learner vocabulary words
from taja (grades A/B/C weighted 3/1.5/1); the objective prioritizes
two-row adjacent-finger scissors, one-row scissors, same-finger movement,
rolling, hand balance, and physical key effort. This is theoretical,
not an actual speed or comfort measurement, and excludes Shift and space
from the movement statistics.

## Normal typing

Select standard **Korean 두벌식** and US/QWERTY English in the OS. The firmware
starts in English. On macOS, configure Ctrl+Space as the previous input
source shortcut. Other platforms may define `KO_LANG_KEY` in config.h
(`CHAM_LANG_KEY` remains a compatibility alias).

- LANG toggles the firmware letter layout and sends the host shortcut.
- SYNC toggles only the firmware layout if the host and keyboard disagree.
- Ctrl/Alt/GUI + letter uses the original English physical shortcut position.
- Space, navigation, symbol layers, Shift+Backspace/Delete, and held
  key repeat work as normal QMK keys.

## taja

1. Run `taja --lang ko` (default optimized Atreus Korean layout).
2. With two input sources configured, tap RAISE, then the right inner
   SYNC key. Practice keeps the optimized Korean letter layer active while
   selecting/keeping the host's English input source. This sends the exact
   same canonical keycodes, without Korean composition.
3. SYNC alone or RAISE → SYNC exits to English. LANG exits practice to
   normal Korean mode. Like any firmware language toggle, align the host
   first if its input source was changed externally.

The old `--lang cham` practice mode in taja is for older firmware only.

## Tests

```
python3 tests/check_ko_layout.py
python3 tests/check_ko_layout.py /path/to/taja/layouts/atreus-ko.txt
cc -std=c11 -Wall -Wextra -Werror -Itests tests/ko_mode_test.c -o /tmp/ko-mode-test
/tmp/ko-mode-test
```

A desktop QMK build/flash and a real macOS IME test are still required.
