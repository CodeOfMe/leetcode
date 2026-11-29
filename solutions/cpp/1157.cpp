// 1157. Online Majority Element In Subarray
#include "common.h"
class MajorityChecker {
public:
    // dp[v] = 元素 v 出现位置列表（递增）；occur = 按频率降序的 (频率, 值)
    unordered_map<int, vector<int>> dp;
    vector<pair<int, int>> occur; // (频率, 值)
    MajorityChecker(vector<int>& arr) {
        for (int i = 0; i < (int)arr.size(); i++) dp[arr[i]].push_back(i);
        for (auto& [k, v] : dp) occur.push_back({(int)v.size(), k});
        sort(occur.begin(), occur.end(), [](auto& a, auto& b) {
            return a.first > b.first;
        });
    }
    int query(int left, int right, int threshold) {
        for (auto& [o, v] : occur) {
            if (o < threshold) break; // 频率不足，后面更小，直接停
            auto& l = dp[v];
            // bisect_left / bisect_right 在 l 上统计 [left,right] 内个数
            int lo = (int)(lower_bound(l.begin(), l.end(), left) - l.begin());
            int hi = (int)(upper_bound(l.begin(), l.end(), right) - l.begin());
            if (hi - lo >= threshold) return v;
        }
        return -1;
    }
};
