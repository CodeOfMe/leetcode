// 875. Koko Eating Bananas
#include "common.h"

class Solution {
public:
    // 二分查找最小吃香蕉速度
    int minEatingSpeed(vector<int>& piles, int h) {
        sort(piles.begin(), piles.end());
        int l = 1, r = piles.back();
        while (l <= r) {
            int mid = (l + r) / 2;
            // 当前速度下吃完所有香蕉需要的时间
            long long hh = 0;
            for (int p : piles) hh += (p + mid - 1) / mid;
            if (hh > h) l = mid + 1;        // 时间超过 H，需要更快
            else if (hh < h) r = mid - 1;   // 时间少于 H，可以慢一些
            else return mid;                // 恰好等于 H，直接返回
        }
        return l;
    }
};
