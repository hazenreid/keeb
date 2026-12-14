#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
command -v kmc >/dev/null || { echo "Install: npm install -g @keymanapp/kmc@18" >&2; exit 1; }
mkdir -p build
kmc build hazen_grid.kmn -o build/hazen_grid.kmx
test -s build/hazen_grid.js
test -s build/hazen_grid.kmx
kmc build hazen_grid.kps -o build/hazen_grid.kmp
test -s build/hazen_grid.kmp
echo "Package: $PWD/build/hazen_grid.kmp"
