// 500. Keyboard Row
#include "common.h"

// 判定单词小写后是否全部落在键盘同一行：取首字母所属行，逐字母校验。
// 三行字符集合用三个掩码表表示（与 Python 的 rows 集合等价）。
static int row_of(char c) {
    if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
    const char* r0 = "qwertyuiop";
    const char* r1 = "asdfghjkl";
    const char* r2 = "zxcvbnm";
    if (strchr(r0, c)) return 0;
    if (strchr(r1, c)) return 1;
    if (strchr(r2, c)) return 2;
    return -1;
}

char** findWords(char** words, int wordsSize, int* returnSize) {
    char** res = (char**)malloc(sizeof(char*) * (wordsSize > 0 ? wordsSize : 1));
    int cnt = 0;
    for (int i = 0; i < wordsSize; i++) {
        int r = -1, ok = 1;
        for (int k = 0; words[i][k]; k++) {
            int rr = row_of(words[i][k]);
            if (r == -1) r = rr;
            else if (rr != r) { ok = 0; break; }
        }
        if (ok) res[cnt++] = words[i];
    }
    *returnSize = cnt;
    return res;
}
