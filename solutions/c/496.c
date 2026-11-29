// 496. Next Greater Element I
#include "common.h"

// 对 nums1 中每个元素，在 nums2 中找到它，再向右找第一个更大者，找不到记 -1。
int* nextGreaterElement(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize) {
    int* out = (int*)malloc(sizeof(int) * (nums1Size > 0 ? nums1Size : 1));
    for (int i = 0; i < nums1Size; i++) {
        int num = nums1[i];
        out[i] = -1;
        // 定位 num 在 nums2 中的位置
        int pos = 0;
        for (int k = 0; k < nums2Size; k++) { if (nums2[k] == num) { pos = k; break; } }
        for (int j = pos + 1; j < nums2Size; j++) {
            if (nums2[j] > num) { out[i] = nums2[j]; break; }
        }
    }
    *returnSize = nums1Size;
    return out;
}
