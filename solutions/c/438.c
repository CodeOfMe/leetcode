// 438. Find All Anagrams in a String
#include "common.h"

// 滑动窗口：维护窗口内字符计数，与 p 的计数比较，相等即找到一个异位词起点。
// 忠实还原 Python：初始窗口为 s[:len(p)-1]，逐步右移并比较计数。
static bool countersEqual(int* a, int* b) {
    for (int i = 0; i < 26; i++) if (a[i] != b[i]) return false;
    return true;
}

int* findAnagrams(char* s, char* p, int* returnSize) {
    int n = (int)strlen(s), m = (int)strlen(p);
    int* out = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    int outN = 0;

    int s_counter[26] = {0}, p_counter[26] = {0};
    // 初始窗口为 s[:m-1]
    for (int i = 0; i < m - 1 && i < n; i++) s_counter[s[i] - 'a']++;
    for (int i = 0; i < m; i++) p_counter[p[i] - 'a']++;

    for (int i = m - 1; i < n; i++) {
        s_counter[s[i] - 'a']++;
        if (countersEqual(s_counter, p_counter))
            out[outN++] = i - m + 1;
        // 移除窗口最左字符，保持窗口大小不变
        s_counter[s[i - m + 1] - 'a']--;
    }

    *returnSize = outN;
    return out;
}
