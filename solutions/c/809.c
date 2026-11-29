// 809. Expressive Words
#include "common.h"

// 先对 S 做游程编码得到 guide（字符 + 连续个数），再逐个单词匹配。
// 匹配规则：字符必须相同；guide 段长度等于 2 而单词段长度为 1 不行（扩展后至少 3）；
// guide 段长度不能小于单词段长度。
int expressiveWords(char* S, char** words, int wordsSize) {
    int n = (int)strlen(S);
    if (n == 0) return 0;
    char gch[100];
    int gcnt[100];
    int g = 0;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j + 1 < n && S[j + 1] == S[j]) j++;
        gch[g] = S[i];
        gcnt[g] = j - i + 1;
        g++;
        i = j + 1;
    }
    int res = 0;
    for (int w = 0; w < wordsSize; w++) {
        char* word = words[w];
        int m = (int)strlen(word);
        int wi = 0, gi = 0;
        while (wi < m) {
            int wj = wi;
            while (wj + 1 < m && word[wj + 1] == word[wj]) wj++;
            int wcnt = wj - wi + 1;
            if (gi >= g || gch[gi] != word[wi] ||
                (gcnt[gi] == 2 && wcnt == 1) || gcnt[gi] < wcnt) break;
            wi = wj + 1;
            gi++;
        }
        if (gi == g) res++;
    }
    return res;
}
