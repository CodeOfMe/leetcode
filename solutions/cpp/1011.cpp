// 1011. Capacity To Ship Packages Within D Days
#include "common.h"
class Solution {
public:
    // 检查最大载重 mx 所需天数
    int check(vector<int>& weights, int mx) {
        int days = 1, cur = 0;
        for (int w : weights) {
            if (cur + w <= mx) cur += w;
            else { days += 1; cur = w; }
        }
        return days;
    }
    int shipWithinDays(vector<int>& weights, int D) {
        int mx = *max_element(weights.begin(), weights.end());
        int sum = accumulate(weights.begin(), weights.end(), 0);
        int l = mx, r = sum;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (check(weights, mid) <= D) r = mid;
            else l = mid + 1;
        }
        return r;
    }
};
