// 792. Number of Matching Subsequences
#include "common.h"
class Solution {
public:
    // 检查 word 是否是 s 的子序列：在 s 中从前往后依次查找每个字符
    bool check_subsequence(const string& s, const string& word) {
        int index = 0;
        for (char ch : word) {
            index = (int)s.find(ch, index) + 1;     // 从当前 index 起查找该字符
            if (index == 0) return false;           // find 返回 npos(-1)+1 == 0 表示找不到
        }
        return true;
    }

    // 统计 words 中有多少字符串是 S 的子序列
    int numMatchingSubseq(string S, vector<string>& words) {
        int total = 0;
        for (auto& w : words) if (check_subsequence(S, w)) total++;
        return total;
    }
};
