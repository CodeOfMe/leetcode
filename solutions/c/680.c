// 680. Valid Palindrome II
#include "common.h"

// dfs: 判断 [l, r] 是否可成为回文，cnt 标记是否已用过那一次删除额度。
// 遇到不相等字符时，至多尝试删除左侧或右侧一个字符。
static bool dfs(const char* s, int l, int r, int cnt) {
    while (l < r && s[l] == s[r]) { l++; r--; }
    if (l >= r) return true;            // 区间检查完毕，是回文
    if (cnt > 0) return false;          // 已用完唯一的删除额度
    // 分别尝试删除左端或右端一个字符后继续判断
    return dfs(s, l + 1, r, 1) || dfs(s, l, r - 1, 1);
}

bool validPalindrome(char* s) {
    int n = (int)strlen(s);
    if (n <= 1) return true;
    return dfs(s, 0, n - 1, 0);
}
