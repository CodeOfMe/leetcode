// 456. 132 Pattern
#include "common.h"

// 逆序遍历，单调栈维护 s3（栈里被弹出的最大值），当前元素小于 s3 即找到 132 模式
bool find132pattern(int* nums, int numsSize) {
    int* stack = (int*)malloc(sizeof(int) * (size_t)numsSize);
    int top = 0;
    long long s3 = LLONG_MIN;
    for (int i = numsSize - 1; i >= 0; i--) {
        long long x = nums[i];
        if (x < s3) { free(stack); return true; }
        while (top > 0 && stack[top - 1] < nums[i]) { s3 = stack[--top]; }
        stack[top++] = nums[i];
    }
    free(stack);
    return false;
}
