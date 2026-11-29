// 581. Shortest Unsorted Continuous Subarray
#include "common.h"

class Solution {
public:
    // 寻找数组中未排序的子数组长度：排序后比较首尾不匹配位置
    int findUnsortedSubarray(vector<int>& nums) {
        vector<int> arr = nums;
        sort(arr.begin(), arr.end());

        int i = 0, n = (int)arr.size();
        for (i = 0; i < n; i++) {
            if (arr[i] != nums[i]) break;
        }
        int j = n - 1;
        while (j >= 0) {
            if (arr[j] != nums[j]) break;
            j -= 1;
        }
        return i < j ? j - i + 1 : 0;
    }
};
