// 324. 摆动排序 II
#include "common.h"
class Solution {
public:
    // 用大顶堆：先把所有元素放入大顶堆，然后交替填充奇数索引和偶数索引
    void wiggleSort(vector<int>& nums) {
        // 构建大顶堆（等价于 Python 里对取负值建最小堆）
        priority_queue<int> heap(nums.begin(), nums.end());

        // 交替填充奇数索引位置（1, 3, 5...），每次弹出最大值
        for (int i = 1; i < (int)nums.size(); i += 2) {
            nums[i] = heap.top(); heap.pop();
        }
        // 交替填充偶数索引位置（0, 2, 4...），每次弹出最大值
        for (int i = 0; i < (int)nums.size(); i += 2) {
            nums[i] = heap.top(); heap.pop();
        }
    }
};
