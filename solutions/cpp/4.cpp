// 4. Median of Two Sorted Arrays
#include "common.h"
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // 合并两个有序数组，并排序
        vector<int> arr;
        for (int x : nums1) arr.push_back(x);
        for (int x : nums2) arr.push_back(x);
        sort(arr.begin(), arr.end());

        int n = arr.size();
        if (n % 2 == 0)
            // 长度为偶数，中位数是中间两个数的平均值
            return (arr[n / 2] + arr[n / 2 - 1]) / 2.0;
        // 长度为奇数，中位数是中间的那个数
        return arr[n / 2];
    }
};
