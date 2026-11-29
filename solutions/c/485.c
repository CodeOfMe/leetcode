// 485. Max Consecutive Ones
#include "common.h"

// cons[0] 当前最大长度，cons[1] 当前连续 1 的长度
int findMaxConsecutiveOnes(int* nums, int numsSize) {
    int cons[2] = {0, 0};
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] == 1) {
            cons[1] += 1;
        } else {
            cons[1] = 0;
        }
        if (cons[1] > cons[0]) cons[0] = cons[1];
    }
    return cons[0];
}
