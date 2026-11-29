// 503. Next Greater Element II
#include "common.h"

// 单调栈 + 遍历两次数组处理环形。stack 存索引，res 初始化为 -1。
int* nextGreaterElements(int* nums, int numsSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    int* stack = (int*)malloc(sizeof(int) * (numsSize > 0 ? numsSize : 1));
    int top = 0; // 栈大小
    for (int i = 0; i < numsSize; i++) res[i] = -1;
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < numsSize; i++) {
            while (top > 0 && nums[stack[top - 1]] < nums[i]) {
                res[stack[--top]] = nums[i];
            }
            if (j == 1 && top == 0) break;
            stack[top++] = i;
        }
    }
    free(stack);
    *returnSize = numsSize;
    return res;
}
