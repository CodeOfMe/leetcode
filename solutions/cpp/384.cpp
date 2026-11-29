// 384. Shuffle an Array
#include "common.h"
class Solution {
    // arr 用于后续操作，org 保存原始配置
    vector<int> arr, org;
public:
    Solution(vector<int>& nums) : arr(nums), org(nums) {}

    vector<int> reset() {  // 恢复到原始配置
        arr = org;
        return arr;
    }

    vector<int> shuffle() {  // Fisher-Yates 随机打乱
        for (int i = (int)arr.size() - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            swap(arr[i], arr[j]);
        }
        return arr;
    }
};
