// 884. Uncommon Words from Two Sentences
#include "common.h"

// 把句子按空格拆成单词，写入 toks（每个 malloc），返回单词个数
static int tokenize(char *s, char **toks) {
    int cnt = 0;
    char *p = s;
    while (*p) {
        while (*p == ' ') p++;
        if (!*p) break;
        char *start = p;
        while (*p && *p != ' ') p++;
        int len = (int)(p - start);
        char *w = (char*)malloc(len + 1);
        memcpy(w, start, len);
        w[len] = '\0';
        toks[cnt++] = w;
    }
    return cnt;
}

// 统计词频
static int findWord(char **toks, int n, const char *w) {
    for (int i = 0; i < n; i++)
        if (strcmp(toks[i], w) == 0) return i;
    return -1;
}

char** uncommonFromSentences(char* s1, char* s2, int* returnSize) {
    // 分别拆分两句话，记录词频
    char *t1[256], *t2[256];
    int n1 = tokenize(s1, t1);
    int n2 = tokenize(s2, t2);

    // 统计词频用的小哈希（线性数组足够）
    char *words[512];
    int freq[512];
    int wc = 0;

    for (int i = 0; i < n1 + n2; i++) {
        char *w = (i < n1) ? t1[i] : t2[i - n1];
        int idx = -1;
        for (int k = 0; k < wc; k++)
            if (strcmp(words[k], w) == 0) { idx = k; break; }
        if (idx == -1) { words[wc] = w; freq[wc] = 1; wc++; }
        else freq[idx]++;
    }

    char **res = (char**)malloc(sizeof(char*) * 512);
    int rc = 0;
    // 只在 s1 出现一次且不在 s2 的单词
    for (int i = 0; i < n1; i++) {
        int idx = -1;
        for (int k = 0; k < wc; k++)
            if (strcmp(words[k], t1[i]) == 0) { idx = k; break; }
        if (freq[idx] == 1 && findWord(t2, n2, t1[i]) == -1) {
            int dup = 0;
            for (int k = 0; k < rc; k++)
                if (strcmp(res[k], t1[i]) == 0) dup = 1;
            if (!dup) res[rc++] = t1[i];
        }
    }
    // 只在 s2 出现一次且不在 s1 的单词
    for (int i = 0; i < n2; i++) {
        int idx = -1;
        for (int k = 0; k < wc; k++)
            if (strcmp(words[k], t2[i]) == 0) { idx = k; break; }
        if (freq[idx] == 1 && findWord(t1, n1, t2[i]) == -1) {
            int dup = 0;
            for (int k = 0; k < rc; k++)
                if (strcmp(res[k], t2[i]) == 0) dup = 1;
            if (!dup) res[rc++] = t2[i];
        }
    }
    *returnSize = rc;
    return res;
}
