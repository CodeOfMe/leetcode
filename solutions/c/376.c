// 376. Wiggle Subsequence
#include "common.h"

// 摆动子序列：统计相邻差符号交替变化的次数（忽略相等）。
// inc 记录上一次差的方向（1 升 -1 降，0 表示尚未确定），方向改变则计数加一。
int wiggleMaxLength(int* nums, int numsSize) {
    if (numsSize <= 2) {
        if (numsSize == 0) return 0;
        if (numsSize == 1) return 1;
        return nums[0] == nums[1] ? 1 : 2;
    }
    // 初始方向：首两个不同则已确定，否则为未确定(0)
    int inc = 0;
    if (nums[0] != nums[1]) inc = (nums[0] < nums[1]) ? 1 : -1;
    int cnt = inc ? 2 : 1;
    for (int i = 2; i < numsSize; i++) {
        if (nums[i - 1] != nums[i] && (inc == 0 || inc != ((nums[i - 1] < nums[i]) ? 1 : -1))) {
            inc = (nums[i - 1] < nums[i]) ? 1 : -1;
            cnt++;
        }
    }
    return cnt;
}
