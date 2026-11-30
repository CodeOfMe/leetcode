// 436. Find Right Interval
#include "common.h"

class Solution {
public:
    // 在按起点排序的 pair 数组 [l, r] 内二分查找第一个起点 >= x 的位置，返回原索引
    int binarySearch(vector<pair<int, int>>& sorted, int l, int r, int x) {
        int found = -1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (sorted[mid].first >= x) {
                r = mid - 1;
                found = mid;
            } else {
                l = mid + 1;
            }
        }
        return found == -1 ? -1 : sorted[found].second;
    }

    vector<int> findRightInterval(vector<vector<int>>& intervals) {
        int n = (int)intervals.size();
        vector<int> res(n);
        // 记录 (起点, 原索引) 并按起点排序
        vector<pair<int, int>> sorted;
        for (int i = 0; i < n; i++) sorted.push_back({intervals[i][0], i});
        sort(sorted.begin(), sorted.end());
        // 对每个区间二分查找右区间
        for (int i = 0; i < n; i++) {
            int x = intervals[sorted[i].second][1]; // 当前区间终点
            res[sorted[i].second] = binarySearch(sorted, i + 1, n - 1, x);
        }
        return res;
    }
};
