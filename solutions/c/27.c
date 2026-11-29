// 27. Remove Element
#include "common.h"

// 双指针：把不等于 val 的元素依次前移，返回新长度
int removeElement(int* nums, int numsSize, int val) {
    int i = 0;
    for (int k = 0; k < numsSize; k++) {
        if (nums[k] != val) {
            nums[i] = nums[k];
            i++;
        }
    }
    return i;
}
