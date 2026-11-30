// 140. Word Break II
#include "common.h"

class Solution {
public:
    // 判断字符串 s 是否可以被 wordDict 分割，并返回所有可能的分割方式
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> words(wordDict.begin(), wordDict.end());
        int n = (int)s.size();

        // 判断给定字符串是否可被字典中的单词分割
        auto breakable = [&]() -> bool {
            vector<int> rightmosts = {0};
            for (int i = 1; i <= n; i++) {
                for (int last_index : rightmosts) {
                    if (words.count(s.substr(last_index, i - last_index))) {
                        rightmosts.push_back(i);
                        if (i == n) return true;
                        break;
                    }
                }
            }
            return false;
        };

        // 使用队列进行广度优先搜索，状态为 (seq, i)
        vector<pair<string, int>> q = {{"", 0}};
        vector<string> res;

        if (breakable()) {
            for (int j = 1; j <= n; j++) {
                vector<pair<string, int>> newq = q;  // new 初始为 q 的拷贝
                for (auto& [seq, i] : q) {
                    if (words.count(s.substr(i, j - i))) {
                        // seq 与单词用空格拼接；seq 为空则直接是单词
                        string joined = seq.empty() ? s.substr(i, j - i) : seq + " " + s.substr(i, j - i);
                        if (j == n) {
                            res.push_back(joined);
                        } else {
                            newq.push_back({joined, j});
                        }
                    }
                }
                q = newq;
            }
        }
        return res;
    }
};
