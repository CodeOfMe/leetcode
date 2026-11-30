// 334. Increasing Triplet Subsequence
#include "common.h"

// 检查是否存在一个严格递增的三元组
bool increasingTriplet(int* nums, int numsSize) {
    bool *flag = (bool*)malloc(sizeof(bool) * numsSize);
    int *val = (int*)malloc(sizeof(int) * numsSize);

    // 第一遍：记录每个位置是否"严格递增"(前面有更小值)，mn 用哨兵标记未初始化
    bool hasMn = false;
    int mn = 0;
    for (int i = 0; i < numsSize; i++) {
        if (!hasMn || nums[i] < mn) { mn = nums[i]; hasMn = true; }
        flag[i] = (mn >= nums[i]) ? false : true;
        val[i] = nums[i];
    }

    // 第二遍：在"递增位"里维护最小值，寻找能否再接一个更大值
    hasMn = false;
    for (int i = 0; i < numsSize; i++) {
        if (flag[i] && (!hasMn || val[i] < mn)) {
            mn = val[i]; hasMn = true;
        } else if (hasMn && mn < val[i]) {
            free(flag); free(val);
            return true;
        }
    }
    free(flag); free(val);
    return false;
}
