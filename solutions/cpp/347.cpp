// 347. Top K Frequent Elements
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 里 Counter(nums).most_common(k)：统计频率后按频率降序取前 k 个。
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        for (int x : nums) cnt[x]++;
        vector<pair<int,int>> v(cnt.begin(), cnt.end());
        // 按频率降序排序（同频率顺序不敏感，与 most_common 一致取高频优先）
        sort(v.begin(), v.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
            return a.second > b.second;
        });
        vector<int> res;
        for (int i = 0; i < k && i < (int)v.size(); i++) res.push_back(v[i].first);
        return res;
    }
};
