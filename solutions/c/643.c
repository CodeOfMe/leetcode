// 643. Maximum Average Subarray I
#include "common.h"

// 定长滑动窗口：维护窗口和，求最大均值
double findMaxAverage(int* nums, int numsSize, int k) {
    // 初始化前 k 个元素之和
    long long window_sum = 0;
    for (int i = 0; i < k; i++) window_sum += nums[i];
    double max_avg = (double)window_sum / k;
    int j = 0;

    for (int i = k; i < numsSize; i++) {
        window_sum += nums[i];
        window_sum -= nums[j];
        double curr_avg = (double)window_sum / k;
        if (curr_avg > max_avg) max_avg = curr_avg;
        j++;
    }
    return max_avg;
}
