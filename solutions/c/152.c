// 152. Maximum Product Subarray
#include "common.h"

int maxProduct(int* nums, int numsSize) {
    // 使用动态规划思路：维护到当前位置的乘积，以及此前的最小正数与最大负数前缀积
    int res = INT_MIN, min_pos = INT_MAX, max_neg = INT_MIN, cur = 1; // 初始化变量

    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];
        // 更新当前乘积值，并根据情况更新最大乘积结果
        cur *= num;
        if (cur > res) {
            res = cur;
        } else if (min_pos != INT_MAX && 0 < cur / min_pos && cur / min_pos > res) {
            res = cur / min_pos;
        } else if (max_neg != INT_MIN && 0 < cur / max_neg && cur / max_neg > res) {
            res = cur / max_neg;
        }

        // 处理当前乘积为 0 的情况，重置相关变量
        if (cur == 0) {
            min_pos = INT_MAX; max_neg = INT_MIN; cur = 1;
        } else if (max_neg < cur && cur < 0) {
            max_neg = cur;
        } else if (0 < cur && cur < min_pos) {
            min_pos = cur;
        }
    }
    return res;
}
