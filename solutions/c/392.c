// 392. Is Subsequence
#include "common.h"

// 判断字符串 s 是否是字符串 t 的子序列
bool isSubsequence(char* s, char* t) {
    int index = -1; // 记录当前字符在 t 中的索引位置
    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        int found = -1;
        // 在 t 中从 index+1 的位置开始寻找 c，若找到则记录位置
        for (int j = index + 1; t[j] != '\0'; j++) {
            if (t[j] == c) { found = j; break; }
        }
        if (found == -1) return false; // 若未找到，则返回 false
        index = found;
    }
    // 如果 s 的所有字符都在 t 中按顺序出现过，则返回 true
    return true;
}
