// 1234. Balanced String
#include "common.h"

// 字符 QWER 映射到下标 0..3
static int idx1234(char c) {
    if (c == 'Q') return 0;
    if (c == 'W') return 1;
    if (c == 'E') return 2;
    return 3; // 'R'
}

int balancedString(char* s) {
    int n = (int)strlen(s);
    int total[4] = {0, 0, 0, 0};
    for (int i = 0; i < n; i++) total[idx1234(s[i])]++;
    // cnt: 每个字符需要替换掉的数量，初始为 max(count - n/4, 0)
    int cnt[4];
    for (int c = 0; c < 4; c++) {
        int v = total[c] - n / 4;
        cnt[c] = v > 0 ? v : 0;
    }
    int res = n, i = 0;
    for (int j = 0; j < n; j++) {
        cnt[idx1234(s[j])]--;
        // 左边界内字符若已被过度覆盖（<0），收缩窗口
        while (i < n && cnt[idx1234(s[i])] < 0) { cnt[idx1234(s[i])]++; i++; }
        // 四个字符需求都被满足，则当前窗口 [i..j] 可替换后达到平衡
        if (cnt[0] <= 0 && cnt[1] <= 0 && cnt[2] <= 0 && cnt[3] <= 0) {
            if (j - i + 1 < res) res = j - i + 1;
        }
    }
    return res;
}
