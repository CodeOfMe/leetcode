// 336. Palindrome Pairs
#include "common.h"

// 判断 s 是否回文
static bool isPal(const char* s, int l, int r) { // [l, r)
    while (l < r) { if (s[l] != s[r - 1]) return false; l++; r--; }
    return true;
}

// 简单字符串哈希表：word -> index（后出现者覆盖，等价 Python 字典推导）
typedef struct { char* w; int idx; } Entry;
static Entry table[4096];

static unsigned long shash(const char* s) {
    unsigned long h = 1469598103934665603UL;
    for (; *s; s++) { h ^= (unsigned char)*s; h *= 1099511628211UL; }
    return h;
}
static void tput(const char* w, int idx) {
    unsigned long h = shash(w) % 4096;
    while (table[h].w && strcmp(table[h].w, w) != 0) h = (h + 1) % 4096;
    table[h].w = (char*)w; table[h].idx = idx;
}
static int tget(const char* w) {
    unsigned long h = shash(w) % 4096;
    while (table[h].w) {
        if (strcmp(table[h].w, w) == 0) return table[h].idx;
        h = (h + 1) % 4096;
    }
    return -1;
}

int** palindromePairs(char** words, int wordsSize, int* returnSize, int** returnColumnSizes) {
    for (int i = 0; i < 4096; i++) table[i].w = NULL;
    for (int i = 0; i < wordsSize; i++) tput(words[i], i);

    int cap = 16, cnt = 0;
    int** res = (int**)malloc(sizeof(int*) * cap);
    char revbuf[64], sufbuf[64], prebuf[64];

    for (int i = 0; i < wordsSize; i++) {
        char* w = words[i];
        int L = (int)strlen(w);
        for (int j = 0; j <= L; j++) {
            // pre = w[0..j), suf = w[j..L)
            // 前半是回文：反转后半查表
            if (isPal(w, 0, j)) {
                int len = L - j;
                for (int k = 0; k < len; k++) sufbuf[k] = w[L - 1 - k];
                sufbuf[len] = '\0';
                if (strcmp(sufbuf, w) != 0) {
                    int idx = tget(sufbuf);
                    if (idx != -1) {
                        if (cnt == cap) { cap *= 2; res = (int**)realloc(res, sizeof(int*) * cap); }
                        res[cnt] = (int*)malloc(sizeof(int) * 2);
                        res[cnt][0] = idx; res[cnt][1] = i; cnt++;
                    }
                }
            }
            // 后半是回文且不是整个串：反转前半查表
            if (j != L && isPal(w, j, L)) {
                for (int k = 0; k < j; k++) prebuf[k] = w[j - 1 - k];
                prebuf[j] = '\0';
                if (strcmp(prebuf, w) != 0) {
                    int idx = tget(prebuf);
                    if (idx != -1) {
                        if (cnt == cap) { cap *= 2; res = (int**)realloc(res, sizeof(int*) * cap); }
                        res[cnt] = (int*)malloc(sizeof(int) * 2);
                        res[cnt][0] = i; res[cnt][1] = idx; cnt++;
                    }
                }
            }
        }
    }
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * cnt);
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = 2;
    return res;
}
