// 139. Word Break
#include "common.h"

class Solution {
public:
    // 判断给定字符串 s 是否能使用 wordDict 中的单词拼接而成
    bool wordBreak(string s, vector<string>& wordDict) {
        // 初始化右边界列表和单词集合
        vector<int> rightmosts = {0};
        unordered_set<string> words(wordDict.begin(), wordDict.end());

        // 遍历字符串 s 的每一个可能的结束位置 i
        for (int i = 1; i <= (int)s.size(); i++) {
            // 对于当前结束位置 i，检查之前所有右边界位置 last_index
            for (int last_index : rightmosts) {
                // 若子串 s[last_index:i] 在单词集合中，则更新右边界列表
                if (words.count(s.substr(last_index, i - last_index))) {
                    rightmosts.push_back(i);
                    if (i == (int)s.size()) return true;  // 已到达字符串末尾
                    break;
                }
            }
        }
        // 未找到满足条件的分割方式
        return false;
    }
};
