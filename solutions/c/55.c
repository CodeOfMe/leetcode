// 55. Jump Game
#include "common.h"

bool canJump(int* nums, int numsSize) {
    // i 当前位置，mx 当前能到达的最大索引
    int i = 0, mx = 0;
    while (i < numsSize && i <= mx) {
        if (nums[i] + i >= numsSize - 1) return true;
        if (i + nums[i] > mx) mx = i + nums[i];
        i += 1;
    }
    return false;
}
