// 599. Minimum Index Sum of Two Lists
#include "common.h"

class Solution {
public:
    vector<string> findRestaurant(vector<string>& list1, vector<string>& list2) {
        unordered_map<string, int> dic;
        // 建立 list2 索引；若同时出现则记录索引和
        unordered_map<string, int> idx2;
        for (int j = 0; j < (int)list2.size(); j++) idx2[list2[j]] = j;
        for (int i = 0; i < (int)list1.size(); i++) {
            auto it = idx2.find(list1[i]);
            if (it != idx2.end()) dic[list1[i]] = i + it->second;
        }

        // 找到最小索引和
        int minIndexSum = INT_MAX;
        for (auto& [k, v] : dic) minIndexSum = min(minIndexSum, v);

        vector<string> res;
        for (auto& [k, v] : dic) {
            if (v == minIndexSum) res.push_back(k);
        }
        return res;
    }
};
