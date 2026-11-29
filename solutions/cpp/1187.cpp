// 1187. Make Array Strictly Increasing
#include "common.h"
class Solution {
public:
    // DP：dp[key]=最小交换次数；arr2 排序后用二分查找替换值
    int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2) {
        sort(arr2.begin(), arr2.end());
        unordered_map<int, int> dp;
        dp[-1] = 0; // 初始状态：上一元素 -1，0 次交换

        for (int i : arr1) {
            unordered_map<int, int> tmp;
            for (auto& [key, cost] : dp) {
                if (i > key) { // 当前元素直接继承上一状态
                    auto it = tmp.find(i);
                    if (it == tmp.end() || cost < it->second) tmp[i] = cost;
                }
                // 用 arr2 中大于 key 的最小值替换当前元素
                auto loc = upper_bound(arr2.begin(), arr2.end(), key);
                if (loc != arr2.end()) {
                    int v = *loc;
                    auto it = tmp.find(v);
                    if (it == tmp.end() || cost + 1 < it->second) tmp[v] = cost + 1;
                }
            }
            dp = move(tmp);
        }

        if (dp.empty()) return -1;
        int res = INT_MAX;
        for (auto& [k, v] : dp) res = min(res, v);
        return res;
    }
};
