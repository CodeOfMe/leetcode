// 643. Maximum Average Subarray I
#include "common.h"

class Solution {
public:
    // 定长滑动窗口：维护窗口和，求最大均值
    double findMaxAverage(vector<int>& nums, int k) {
        long long window_sum = 0;
        for (int i = 0; i < k; i++) window_sum += nums[i];
        double max_avg = (double)window_sum / k;
        int j = 0;
        for (int i = k; i < (int)nums.size(); i++) {
            window_sum += nums[i];
            window_sum -= nums[j];
            max_avg = std::max(max_avg, (double)window_sum / k);
            j++;
        }
        return max_avg;
    }
};
