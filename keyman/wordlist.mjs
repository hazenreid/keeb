import fs from 'node:fs';
const [ko, en, output] = process.argv.slice(2);
if (!ko || !en || !output) throw new Error('Usage: node wordlist.mjs ko.txt en.txt output.tsv');
const combined = new Map();
for (const [lang, path, pattern] of [
  ['ko', ko, /^[가-힣]+$/u],
  ['en', en, /^[a-z]+(?:'[a-z]+)*$/u],
]) {
  const counts = new Map();
  for (const line of fs.readFileSync(path, 'utf8').split(/\r?\n/)) {
    const match = line.trim().match(/^(\S+)\s+(\d+)$/u);
    if (!match) continue;
    const word = match[1].normalize('NFC').toLowerCase();
    const count = Number(match[2]);
    if (!pattern.test(word) || !Number.isSafeInteger(count) || count < 1) continue;
    counts.set(word, (counts.get(word) || 0) + count);
  }
  if (counts.size < 10000) throw new Error(lang + ': unexpectedly small dictionary: ' + counts.size);
  const max = Math.max(...counts.values());
  for (const [word, count] of counts) {
    combined.set(word, Math.max(1, Math.round(count / max * 1000000)));
  }
  console.log(lang + ': ' + counts.size + ' entries');
}
fs.writeFileSync(output, [...combined].map(([word, weight]) => word + '\t' + weight).join('\n') + '\n');
