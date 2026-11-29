// 784. Letter Case Permutation
#include "common.h"
#include <cctype>
class Solution {
public:
    // BFS：bfs 保存当前生成的所有大小写组合，逐字符扩展
    vector<string> letterCasePermutation(string S) {
        vector<string> bfs{""};
        for (char c : S) {
            vector<string> next;
            if (isdigit(c)) {
                // 数字：直接追加到每个已有组合之后
                for (auto& s : bfs) next.push_back(s + c);
            } else {
                // 字母：生成小写与大写两种可能
                for (auto& s : bfs) next.push_back(s + (char)tolower(c));
                for (auto& s : bfs) next.push_back(s + (char)toupper(c));
            }
            bfs = move(next);
        }
        return bfs;
    }
};
