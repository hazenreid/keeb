// One shared model because the keyboard changes layers, not language tags.
const source: LexicalModelSource = {
  format: 'trie-1.0',
  wordBreaker: { use: 'default' },
  languageUsesCasing: true,
  sources: ['build/bilingual.tsv'],
  searchTermToKey: function (wordform: string): string {
    const initials = 'ㄱㄲㄴㄷㄸㄹㅁㅂㅃㅅㅆㅇㅈㅉㅊㅋㅌㅍㅎ';
    const vowels = ['ㅏ','ㅐ','ㅑ','ㅒ','ㅓ','ㅔ','ㅕ','ㅖ','ㅗ','ㅗㅏ','ㅗㅐ','ㅗㅣ','ㅛ','ㅜ','ㅜㅓ','ㅜㅔ','ㅜㅣ','ㅠ','ㅡ','ㅡㅣ','ㅣ'];
    const finals = ['ㄱ','ㄲ','ㄱㅅ','ㄴ','ㄴㅈ','ㄴㅎ','ㄷ','ㄹ','ㄹㄱ','ㄹㅁ','ㄹㅂ','ㄹㅅ','ㄹㅌ','ㄹㅍ','ㄹㅎ','ㅁ','ㅂ','ㅂㅅ','ㅅ','ㅆ','ㅇ','ㅈ','ㅊ','ㅋ','ㅌ','ㅍ','ㅎ'];
    return Array.from(wordform.normalize('NFKD').toLowerCase()).map(c => {
      const n = c.charCodeAt(0);
      if (n >= 0x1100 && n <= 0x1112) return initials[n - 0x1100];
      if (n >= 0x1161 && n <= 0x1175) return vowels[n - 0x1161];
      if (n >= 0x11a8 && n <= 0x11c2) return finals[n - 0x11a8];
      return c;
    }).join('');
  },
};
export default source;
