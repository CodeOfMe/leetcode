// 480. Sliding Window Median
#include "common.h"
class Solution {
public:
    // 维护有序窗口：先排序初始窗口，每次移除最左元素 a 并插入新元素 b，
    // 中位数取 window[k/2] 与 window[k-k/2-1] 的平均（对应 Python 的 window[~(k//2)]）
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        vector<int> window(nums.begin(), nums.begin() + k);
        sort(window.begin(), window.end());
        vector<double> medians;
        for (int idx = 0; idx + k - 1 < (int)nums.size(); idx++) {
            int a = nums[idx];
            int b = nums[idx + k - 1];
            int mid1 = k / 2;
            int mid2 = k - k / 2 - 1;
            medians.push_back(((double)window[mid1] + (double)window[mid2]) / 2.0);
            // 移除最左元素 a（remove 删除第一个匹配）
            window.erase(find(window.begin(), window.end(), a));
            // 插入 b 并保持有序（bisect.insort）
            window.insert(lower_bound(window.begin(), window.end(), b), b);
        }
        return medians;
    }
};
