// 392. Is Subsequence
#include "common.h"
class Solution {
public:
    // 判断字符串 s 是否是字符串 t 的子序列
    bool isSubsequence(string s, string t) {
        int index = -1; // 记录当前字符在 t 中的索引位置
        for (char c : s) {
            // 在 t 中从 index+1 的位置开始寻找 c，若找到则更新 index
            size_t found = t.find(c, index + 1);
            if (found == string::npos) return false; // 若未找到，则返回 false
            index = (int)found;
        }
        // 如果 s 的所有字符都在 t 中按顺序出现过，则返回 true
        return true;
    }
};
