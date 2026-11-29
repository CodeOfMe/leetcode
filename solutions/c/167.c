// 167. Two Sum II - Input Array Is Sorted
#include "common.h"

// 双指针法：left 从数组开头出发，right 从数组末尾出发，根据两数之和与目标值的关系调整指针。返回 1-based 索引。
int* twoSum(int* numbers, int numbersSize, int target, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    int left = numbers[0];      // 左指针指向第一个元素
    int right = numbers[numbersSize - 1]; // 右指针指向最后一个元素
    int i = 0, j = 0;           // 分别记录左右指针对应的索引偏移
    while (1) {
        int current_sum = left + right;
        if (current_sum > target) {       // 当前和大于目标值，右指针左移
            j += 1;
            right = numbers[numbersSize - 1 - j];
        } else if (current_sum < target) { // 当前和小于目标值，左指针右移
            i += 1;
            left = numbers[i];
        } else {                          // 找到正确解，返回 1-based 索引
            res[0] = i + 1;
            res[1] = numbersSize - j;
            return res;
        }
    }
}
