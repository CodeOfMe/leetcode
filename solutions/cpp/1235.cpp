// 1235. Maximum Profit in Job Scheduling
#include <array>
#include "common.h"
class Solution {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<array<int,3>> jobs(n);
        for (int i = 0; i < n; i++) jobs[i] = {startTime[i], endTime[i], profit[i]};
        sort(jobs.begin(), jobs.end(), [](auto& a, auto& b){ return a[1] < b[1]; }); // 按结束时间排序
        // dp 对应 Python 里 dp=[[0,0]]，保存 (结束时间, 最大收益)
        vector<pair<int,int>> dp = {{0, 0}};
        for (auto& job : jobs) {
            int s = job[0], e = job[1], p = job[2];
            // bisect(dp, [s+1]) - 1：最后一个 end <= s 的下标
            int lo = 0, hi = dp.size(); // 第一个 end > s 的位置
            while (lo < hi) { int mid = (lo + hi) / 2; if (dp[mid].first <= s) lo = mid + 1; else hi = mid; }
            int i = lo - 1;
            if (dp[i].second + p > dp.back().second) dp.push_back({e, dp[i].second + p});
        }
        return dp.back().second;
    }
};
