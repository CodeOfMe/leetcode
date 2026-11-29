// 495. Teemo Attacking
#include "common.h"

// 将中毒时间排序，逐段累加有效时长：每段贡献为 (本次结束点 - 上一结束点)，
// 重叠部分自动被裁剪。忠实还原 Python 逻辑。
static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int findPoisonedDuration(int* timeSeries, int timeSeriesSize, int poisonDuration) {
    // 排序输入（与 Python 中 sort() 等价）
    qsort(timeSeries, timeSeriesSize, sizeof(int), cmp_int);
    int result = 0, upper_limit = 0;
    for (int idx = 0; idx < timeSeriesSize; idx++) {
        int time = timeSeries[idx];
        if (time > upper_limit) upper_limit = time;
        result += (time + poisonDuration - upper_limit);
        upper_limit = time + poisonDuration;
    }
    return result;
}
