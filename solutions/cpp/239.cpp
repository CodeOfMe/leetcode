// 239. Sliding Window Maximum
#include "common.h"
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;  // 统计元素出现次数
        priority_queue<int> heap;      // 最大堆，维护当前窗口的最大值
        vector<int> res;

        for (int i = 0; i < (int)nums.size(); i++) {
            int num = nums[i];
            heap.push(num);            // 当前数入堆，并更新计数
            cnt[num]++;

            // 懒删除：堆顶若已不在窗口内（计数为 0）则弹出
            while (cnt[heap.top()] == 0) heap.pop();

            if (i >= k - 1) {
                res.push_back(heap.top());   // 堆顶即窗口最大值
                cnt[nums[i - k + 1]]--;      // 移出窗口最左元素
            }
        }
        return res;
    }
};
