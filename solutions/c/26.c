// 26. Remove Duplicates from Sorted Array
#include "common.h"

// 逆向遍历，删除相邻相等的元素，返回删除的元素个数（与原 Python 语义一致）
int removeDuplicates(int* nums, int numsSize) {
    int n = numsSize;
    int len = n; // 当前数组的逻辑长度
    // 从倒数第二个元素开始向前检查相邻两个元素是否相等，相等则删除该元素并前移后续元素
    for (int i = n - 1; i >= 1; i--) {
        if (i < len && nums[i] == nums[i - 1]) {
            for (int j = i; j + 1 < len; j++) nums[j] = nums[j + 1]; // 删除索引 i 处的元素
            len--;
        }
    }
    return n - len; // 返回删除的元素个数
}
