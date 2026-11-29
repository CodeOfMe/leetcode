// 852. Peak Index in a Mountain Array
#include "common.h"

class Solution {
public:
    // 找到最大值对应的索引即为峰值索引
    int peakIndexInMountainArray(vector<int>& arr) {
        return (int)(max_element(arr.begin(), arr.end()) - arr.begin());
    }
};
