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

# Build a separate dictionary package.
revision=525f9b560de45753a5ea01069454e72e9aa541c6
for lang in ko en; do
    url="https://raw.githubusercontent.com/hermitdave/FrequencyWords/$revision/content/2018/$lang/${lang}_50k.txt"
    if [[ ! -s "build/${lang}-$revision.txt" ]]; then
        curl --fail --location --silent --show-error --retry 3 "$url" -o "build/${lang}-$revision.txt.tmp"
        mv "build/${lang}-$revision.txt.tmp" "build/${lang}-$revision.txt"
    fi
done
node wordlist.mjs "build/ko-$revision.txt" "build/en-$revision.txt" build/bilingual.tsv
kmc build hazenreid.ko.bilingual.model.ts -o build/hazenreid.ko.bilingual.model.js
test -s build/hazenreid.ko.bilingual.model.js
kmc build hazenreid.ko.bilingual.model.kps -o build/hazenreid.ko.bilingual.model.kmp
test -s build/hazenreid.ko.bilingual.model.kmp
echo "Dictionary: $PWD/build/hazenreid.ko.bilingual.model.kmp"
