// 630. Course Schedule III
#include "common.h"
class Solution {
public:
    // 最多能完成的课程数：按结束时间排序，贪心 + 大顶堆。
    // 每次加入当前课程时长；若总时长超过该课程结束时间，则移除时长最大的一门。
    int scheduleCourse(vector<vector<int>>& courses) {
        // 按结束时间排序
        sort(courses.begin(), courses.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });

        priority_queue<int> pq;   // 大顶堆：存选中课程的时长
        int start = 0;            // 当前已完成课程的时间总和

        for (auto& c : courses) {
            int t = c[0], end = c[1];
            start += t;          // 加入当前课程所需时间
            pq.push(t);

            while (start > end) {        // 总时长超过结束时间
                start -= pq.top();       // 移除时长最大的课程
                pq.pop();
            }
        }
        return (int)pq.size();
    }
};
