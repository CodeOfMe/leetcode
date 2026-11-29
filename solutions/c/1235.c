// 1235. Maximum Profit in Job Scheduling
#include "common.h"

typedef struct { int s, e, p; } Job1235;

static int cmpJob1235(const void* a, const void* b) {
    return ((Job1235*)a)->e - ((Job1235*)b)->e; // 按结束时间排序
}

int jobScheduling(int* startTime, int startTimeSize, int* endTime, int endTimeSize, int* profit, int profitSize) {
    int n = startTimeSize;
    Job1235* jobs = (Job1235*)malloc(sizeof(Job1235) * n);
    for (int i = 0; i < n; i++) { jobs[i].s = startTime[i]; jobs[i].e = endTime[i]; jobs[i].p = profit[i]; }
    qsort(jobs, n, sizeof(Job1235), cmpJob1235);
    // dp_e/dp_v 对应 Python 里 dp=[[0,0]]，保存 (结束时间, 最大收益)
    int* dp_e = (int*)malloc(sizeof(int) * (n + 1));
    int* dp_v = (int*)malloc(sizeof(int) * (n + 1));
    int dn = 1; dp_e[0] = 0; dp_v[0] = 0;
    for (int k = 0; k < n; k++) {
        int s = jobs[k].s;
        // bisect(dp, [s+1]) - 1：最后一个 end <= s 的下标，二分查找
        int lo = 0, hi = dn; // 第一个 end > s 的位置
        while (lo < hi) { int mid = (lo + hi) / 2; if (dp_e[mid] <= s) lo = mid + 1; else hi = mid; }
        int i = lo - 1;
        if (dp_v[i] + jobs[k].p > dp_v[dn - 1]) {
            dp_e[dn] = jobs[k].e; dp_v[dn] = dp_v[i] + jobs[k].p; dn++;
        }
    }
    int ans = dp_v[dn - 1];
    free(jobs); free(dp_e); free(dp_v);
    return ans;
}
