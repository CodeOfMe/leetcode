// 88. Merge Sorted Array
#include "common.h"
class Solution {
public:
    // 把 nums2 合并进 nums1，nums1 前 m 个元素有效、nums2 前 n 个有效，结果写回 nums1
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        // 双指针从后向前比较和填充元素
        while (m > 0 && n > 0) {
            if (nums1[m - 1] >= nums2[n - 1]) {
                nums1[m + n - 1] = nums1[m - 1];
                m--;
            } else {
                nums1[m + n - 1] = nums2[n - 1];
                n--;
            }
        }
        // 把剩余的 nums2 元素填充到 nums1 中
        if (n > 0) {
            for (int i = 0; i < n; i++) nums1[i] = nums2[i];
        }
    }
};
