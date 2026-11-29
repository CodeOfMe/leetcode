// 56. Merge Intervals
#include "common.h"
class Solution {
public:
    // 按起点排序后线性合并重叠区间
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};

        // 按起点排序
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });

        vector<vector<int>> res;
        for (auto& interval : intervals) {
            if (res.empty() || res.back()[1] < interval[0]) {
                res.push_back(interval); // 结果为空或与上一个不重叠
            } else {
                res.back()[1] = max(res.back()[1], interval[1]); // 重叠，合并
            }
        }
        return res;
    }

    // 57. Insert Interval：插入新区间后复用 merge 逻辑
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        intervals.push_back(newInterval);
        return merge(intervals);
    }
};
