#!/bin/bash
set -euo pipefail

KEEB_PATH="$(dirname "$(dirname "$(realpath "$0")")")"
DOWNLOADS="$HOME/Downloads"

bash "$KEEB_PATH/keyman/build.sh"
mkdir -p "$DOWNLOADS"
command cp -f "$KEEB_PATH/keyman/build/hazen_grid.kmp" "$DOWNLOADS/hazen_grid.kmp"
echo "Saved: $DOWNLOADS/hazen_grid.kmp"
command cp -f "$KEEB_PATH/keyman/build/hazenreid.ko.bilingual.model.kmp" "$DOWNLOADS/hazenreid.ko.bilingual.model.kmp"
echo "Saved: $DOWNLOADS/hazenreid.ko.bilingual.model.kmp"
