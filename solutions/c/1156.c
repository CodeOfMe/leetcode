// 1156. Swap For Longest Repeated Character Substring
#include "common.h"

// 把字符串按连续相同字符分组 (字符 c, 长度 k)。
// 单组可 +1（若该字符总数还有剩余），或夹缝为 1 时把左右同字符两组拼起来。
int maxRepOpt1(char* text) {
    // 先统计每个字符总次数
    int count[26] = {0};
    for (char* p = text; *p; p++) count[*p - 'a']++;

    // 分组
    int n = (int)strlen(text);
    int gc = n, gn = 0; // 最多 n 组
    int* cch = (int*)malloc(sizeof(int) * gc);
    int* ck = (int*)malloc(sizeof(int) * gc);
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && text[j] == text[i]) j++;
        cch[gn] = text[i] - 'a';
        ck[gn] = j - i;
        gn++;
        i = j;
    }

    int res = 0;
    for (int i = 0; i < gn; i++) {
        int v = ck[i] + 1;
        if (v > count[cch[i]]) v = count[cch[i]]; // min(k+1, count[c])
        if (v > res) res = v;
    }
    for (int i = 1; i < gn - 1; i++) {
        if (cch[i - 1] == cch[i + 1] && ck[i] == 1) {
            int v = ck[i - 1] + ck[i + 1] + 1;
            if (v > count[cch[i + 1]]) v = count[cch[i + 1]];
            if (v > res) res = v;
        }
    }
    free(cch); free(ck);
    return res;
}
