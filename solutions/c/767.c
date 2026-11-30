// 767. Reorganize String
#include "common.h"

// 忠实还原 Python 的 Counter.most_common 贪心：每次取剩余频次最高的字符，
// 若与上一个相同或计数为 0，则退到次高；都不可用则返回空串。
// 为保持与 Python 一致的稳定顺序，most_common 按频次降序、同频次按首次出现顺序。

static int order[26];      // 首次出现顺序的字符索引
static int cnt[26];        // 每个字符剩余计数
static int distinct;       // 不同字符数

// 构造 most_common：返回按频次降序（同频次保持首次出现顺序）的字符索引数组
static void most_common(int* out) {
    for (int k = 0; k < distinct; k++) out[k] = order[k];
    // 稳定插入排序按 cnt 降序
    for (int a = 1; a < distinct; a++) {
        int key = out[a];
        int b = a - 1;
        while (b >= 0 && cnt[out[b]] < cnt[key]) { out[b + 1] = out[b]; b--; }
        out[b + 1] = key;
    }
}

char* reorganizeString(char* S) {
    for (int i = 0; i < 26; i++) cnt[i] = 0;
    distinct = 0;
    bool seen[26] = {0};
    for (char* p = S; *p; p++) {
        int idx = *p - 'a';
        if (!seen[idx]) { seen[idx] = true; order[distinct++] = idx; }
        cnt[idx]++;
    }

    int n = (int)strlen(S);
    char* res = (char*)malloc(n + 1);
    int rlen = 0;

    int mc[26];
    while (rlen < n) {
        most_common(mc);
        int i = 0;
        int c = mc[0];
        while (i + 1 < distinct &&
               ((rlen > 0 && res[rlen - 1] == (char)(c + 'a')) || cnt[c] == 0)) {
            i++;
            c = mc[i];
        }
        if (cnt[c] == 0 || (rlen > 0 && res[rlen - 1] == (char)(c + 'a'))) {
            res[0] = '\0';
            return res;
        }
        res[rlen++] = (char)(c + 'a');
        cnt[c]--;
    }
    res[rlen] = '\0';
    return res;
}
