// 697. Degree of an Array
#include "common.h"
class Solution {
public:
    // 记录每个值的频率与首末位置，取频率等于度数的最小跨度
    int findShortestSubArray(vector<int>& nums) {
        unordered_map<int, int> cnt;
        unordered_map<int, int> first;
        unordered_map<int, int> last;
        int degree = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            if (!cnt.count(nums[i])) first[nums[i]] = i;
            cnt[nums[i]]++;
            last[nums[i]] = i;
            degree = max(degree, cnt[nums[i]]);
        }
        int best = INT_MAX;
        for (auto& kv : cnt)
            if (kv.second == degree)
                best = min(best, last[kv.first] - first[kv.first] + 1);
        return best;
    }
};
