// 300. Longest Increasing Subsequence
#include "common.h"

// 贪心 + 二分：tails[i] 存长度为 i+1 的递增子序列的最小结尾元素，
// size 记录当前能构造的最长递增子序列长度。
int lengthOfLIS(int* nums, int numsSize) {
    int* tails = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    int size = 0;
    for (int t = 0; t < numsSize; t++) {
        int x = nums[t];
        // 在 tails[0..size) 中二分找第一个 >= x 的位置 i
        int i = 0, j = size;
        while (i != j) {
            int m = (i + j) / 2;
            if (tails[m] < x) i = m + 1;
            else j = m;
        }
        tails[i] = x;
        if (i + 1 > size) size = i + 1;
    }
    free(tails);
    return size;
}
