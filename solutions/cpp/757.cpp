// 757. Set Intersection Size At Least Two
#include "common.h"
class Solution {
public:
    int intersectionSizeTwo(vector<vector<int>>& intervals) {
        // 按区间结束位置升序排序，贪心维护已选整数集合 solution（升序）
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 if (a[1] != b[1]) return a[1] < b[1];
                 return a[0] < b[0];
             });
        vector<int> solution;
        for (auto& iv : intervals) {
            int start = iv[0], end = iv[1];
            if (solution.empty() || solution.back() < start) {
                // 区间内一个已选数都没有：补两个
                solution.push_back(end - 1);
                solution.push_back(end);
            } else if (solution[solution.size() - 2] < start) {
                // 只有一个已选数落在区间内：再补一个
                solution.push_back(end);
            }
        }
        return solution.size();
    }
};
