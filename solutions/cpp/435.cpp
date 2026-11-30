// 435. Non-overlapping Intervals
#include "common.h"

class Solution {
public:
    // 按结束时间排序后贪心：重叠就移除，否则更新当前终点
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });

        int res = 0;
        long long curr = LLONG_MIN; // 负无穷，确保第一个区间被选中
        for (auto& iv : intervals) {
            if (curr > iv[0]) {
                res++;          // 有重叠，增加移除数
            } else {
                curr = iv[1];   // 更新当前终点
            }
        }
        return res;
    }
};
