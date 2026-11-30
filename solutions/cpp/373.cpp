// 373. Find K Pairs with Smallest Sums
#include "common.h"

class Solution {
public:
    // 最小堆存 (和, i, j)，先把 nums1[i] 配 nums2[0] 入堆，
    // 每次弹最小再推入 (i, j+1)，取满 k 对。
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<vector<int>> res;
        if (nums1.empty() || nums2.empty() || k <= 0) return res;
        int n = (int)nums2.size();
        using T = tuple<int, int, int>;  // sum, i, j
        priority_queue<T, vector<T>, greater<T>> heap;
        for (int i = 0; i < (int)nums1.size(); i++)
            heap.emplace(nums1[i] + nums2[0], i, 0);
        int cnt = 0;
        while (!heap.empty() && cnt < k) {
            auto [sm, i, j] = heap.top(); heap.pop();
            (void)sm;
            cnt++;
            res.push_back({nums1[i], nums2[j]});
            if (j + 1 < n) heap.emplace(nums1[i] + nums2[j + 1], i, j + 1);
        }
        return res;
    }
};
