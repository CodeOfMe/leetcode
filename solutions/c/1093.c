// 1093. Statistics from a Large Sample
#include "common.h"

// bisect_right：返回第一个使 acc[idx] > x 的下标（等价 Python 的 bisect.bisect）
static int bisect_right1093(const long long* acc, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (acc[mid] <= x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// 计算统计量：最小值、最大值、均值、中位数和众数。返回 5 个 double。
double* sampleStats(int* count, int countSize, int* returnSize) {
    // 累积计数 acc，用于计算均值、中位数
    long long* acc = (long long*)malloc(sizeof(long long) * countSize);
    long long run = 0;
    for (int i = 0; i < countSize; i++) { run += count[i]; acc[i] = run; }
    long long total = acc[countSize - 1];

    // 构造有效数据 arr = [(i, count[i])]，并计算均值与众数
    double mean_num = 0.0; // sum(i * c)
    int minVal = -1, maxVal = -1;
    long long modeCnt = -1; int modeVal = 0;
    for (int i = 0; i < countSize; i++) {
        if (count[i] == 0) continue;
        if (minVal == -1) minVal = i;
        maxVal = i;
        mean_num += (double)i * (double)count[i];
        // 众数取出现次数最多的数值（Python max 取首个最大，等价于严格大于才更新）
        if ((long long)count[i] > modeCnt) { modeCnt = count[i]; modeVal = i; }
    }

    double mean = mean_num / (double)total;

    // 中位数：在累积计数数组中找两个中间位置的索引（bisect_right）
    int m1 = bisect_right1093(acc, countSize, (total - 1) / 2);
    int m2 = bisect_right1093(acc, countSize, total / 2);

    double* res = (double*)malloc(sizeof(double) * 5);
    res[0] = (double)minVal;
    res[1] = (double)maxVal;
    res[2] = mean;
    res[3] = ((double)m1 + (double)m2) / 2.0;
    res[4] = (double)modeVal;
    *returnSize = 5;
    free(acc);
    return res;
}
