// 220. Contains Duplicate III
#include "common.h"
class Solution {
public:
    // 桶哈希：桶宽为 t+1，检查当前桶与相邻桶内是否存在差值 <= t 的元素
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int k, int t) {
        if (t < 0) return false;
        unordered_map<long long, long long> d;  // 桶号 -> 桶内数值
        long long w = (long long)t + 1;
        for (int i = 0; i < (int)nums.size(); i++) {
            long long x = nums[i];
            long long m = floor((double)x / w);  // 对齐 Python 的向下取整
            if (d.count(m) ||
                (d.count(m - 1) && x - d[m - 1] <= t) ||
                (d.count(m + 1) && d[m + 1] - x <= t)) {
                return true;
            }
            d[m] = x;
            if (i >= k) {
                long long old = floor((double)nums[i - k] / w);
                d.erase(old);
            }
        }
        return false;
    }
};
