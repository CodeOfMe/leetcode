// 31. Next Permutation
#include "common.h"

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

// 从后向前找第一个可比位置 l，再找比它大的最右元素 r 交换，剩余部分排序
void nextPermutation(int* nums, int numsSize) {
    bool perm = false;
    int l = numsSize - 2;

    while (l >= 0) {
        int r = numsSize - 1;
        // 找比 nums[l] 大的最右元素
        while (l < r && nums[r] <= nums[l]) r--;

        if (r <= l) {
            l--;
        } else {
            // 交换 l 与 r，并把 l+1 之后的部分排序得到下一个排列
            int tmp = nums[l];
            nums[l] = nums[r];
            // 对 nums[l+1..r-1] 加上原 nums[l] 与 nums[r+1..] 一起排序
            // 等价做法：交换后直接对 l+1..end 排序（升序）
            nums[r] = tmp;
            qsort(nums + l + 1, numsSize - (l + 1), sizeof(int), cmp_int);
            perm = true;
            break;
        }
    }

    if (!perm) {
        qsort(nums, numsSize, sizeof(int), cmp_int);
    }
}
