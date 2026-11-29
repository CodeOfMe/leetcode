// 491. Non-decreasing Subsequences
#include "common.h"
class Solution {
public:
    vector<vector<int>> findSubsequences(vector<int>& nums) {
        // 用 set 去重，忠实还原 Python 的集合增量构造：
        // 每来一个 num，把集合中“空或末尾<=num”的序列追加 num 后并回集合。
        set<vector<int>> subs;
        subs.insert(vector<int>{});
        for (int num : nums) {
            vector<vector<int>> add;
            for (auto& sub : subs) {
                if (sub.empty() || sub.back() <= num) {
                    vector<int> t = sub;
                    t.push_back(num);
                    add.push_back(t);
                }
            }
            for (auto& t : add) subs.insert(t);
        }
        vector<vector<int>> res;
        for (auto& sub : subs) if (sub.size() >= 2) res.push_back(sub);
        return res;
    }
};
