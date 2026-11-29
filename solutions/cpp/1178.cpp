// 1178. Number of Valid Words for Each Puzzle
#include "common.h"
class Solution {
public:
    // 单词字母集合压成 bitmask 去重计数；每个谜题固定首字母 must，
    // 枚举剩余字母的所有子集 sub，累加 cnt[sub|must]，与 Python 枚举 combinations 等价。
    int getmask(const string& w) {
        int m = 0;
        for (char c : w) m |= 1 << (c - 'a');
        return m;
    }
    vector<int> findNumOfValidWords(vector<string>& words, vector<string>& puzzles) {
        unordered_map<int, int> cnt;
        for (auto& w : words) cnt[getmask(w)]++;
        vector<int> res;
        for (auto& p : puzzles) {
            int must = 1 << (p[0] - 'a');
            int mask = getmask(p) ^ must; // rest
            int total = 0, sub = mask;
            while (true) {
                auto it = cnt.find(sub | must);
                if (it != cnt.end()) total += it->second;
                if (sub == 0) break;
                sub = (sub - 1) & mask;
            }
            res.push_back(total);
        }
        return res;
    }
};
