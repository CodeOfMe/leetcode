// 410. Split Largest Sum of an Array
#include "common.h"
class Solution {
public:
    // 验证在最大子数组和不超过 mid 的前提下，分割数是否小于 m
    bool valid(long long mid, vector<int>& nums, int m) {
        long long cnt = 0, sm = 0;
        for (int num : nums) {
            sm += num;
            if (sm > mid) {
                cnt += 1;
                if (cnt >= m) return false;
                sm = num;
            }
        }
        return true;
    }

    // 二分查找最小的最大子数组和
    int splitArray(vector<int>& nums, int m) {
        long long mx = 0, sum = 0;
        for (int x : nums) { mx = max(mx, (long long)x); sum += x; }
        long long l = mx, h = sum;
        while (l < h) {
            long long mid = (l + h) / 2;
            if (valid(mid, nums, m)) h = mid;
            else l = mid + 1;
        }
        return (int)l;
    }
};
