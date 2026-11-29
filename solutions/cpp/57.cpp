// 57. Insert Interval
#include "common.h"
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        // 先把完全在左侧的区间加入结果，再合并重叠，最后拼接右侧
        vector<vector<int>> res;
        int i = 0, n = intervals.size();
        int nl = newInterval[0], nr = newInterval[1];
        for (; i < n; i++) {
            if (nr < intervals[i][0]) break;
            else if (intervals[i][1] < nl) res.push_back(intervals[i]);
            else {
                nl = min(intervals[i][0], nl);
                nr = max(intervals[i][1], nr);
            }
        }
        res.push_back({nl, nr});
        for (; i < n; i++) res.push_back(intervals[i]);
        return res;
    }
};
