// 594. Longest Harmonious Subsequence
#include "common.h"

class Solution {
public:
    int findLHS(vector<int>& nums) {
        unordered_map<int, int> dic;
        for (int x : nums) dic[x]++;
        int res = 0;
        for (auto& [k, v] : dic) {
            auto it = dic.find(k + 1);
            if (it != dic.end()) res = max(res, v + it->second);
        }
        return res;
    }
};
