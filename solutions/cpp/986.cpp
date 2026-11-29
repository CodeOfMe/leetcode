// 986. Interval List Intersections
#include "common.h"
struct Interval { int start; int end; };
class Solution {
public:
    vector<Interval> intervalIntersection(vector<Interval>& A, vector<Interval>& B) {
        vector<Interval> res;
        int i = 0, j = 0;
        // 双指针遍历两个有序区间列表
        while (i < (int)A.size() && j < (int)B.size()) {
            int s = max(A[i].start, B[j].start);
            int e = min(A[i].end, B[j].end);
            if (s <= e) res.push_back(Interval{s, e});  // 有交集才加入
            // 谁的右端点小谁后移；相等时两个都后移
            if (A[i].end < B[j].end) i++;
            else if (A[i].end == B[j].end) { i++; j++; }
            else j++;
        }
        return res;
    }
};
