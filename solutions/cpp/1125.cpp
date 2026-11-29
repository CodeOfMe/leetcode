// 1125. The Smallest Sufficient Team
#include "common.h"
class Solution {
public:
    vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
        int n = req_skills.size(), m = people.size();
        unordered_map<string, int> key; // 技能 -> 索引
        for (int i = 0; i < n; i++) key[req_skills[i]] = i;
        unordered_map<int, vector<int>> dp; // 技能集 -> 人员集合
        dp[0] = {};
        for (int i = 0; i < m; i++) {
            int his = 0; // 当前人的技能状态
            for (auto& skill : people[i])
                if (key.count(skill)) his |= 1 << key[skill];
            for (auto& [skill_set, need] : vector<pair<int, vector<int>>>(dp.begin(), dp.end())) {
                int with_him = skill_set | his; // 包含当前人的技能集合
                if (with_him == skill_set) continue;
                auto it = dp.find(with_him);
                if (it == dp.end() || it->second.size() > need.size() + 1) {
                    vector<int> v = need; v.push_back(i);
                    dp[with_him] = v;
                }
            }
        }
        return dp[(1 << n) - 1];
    }
};
