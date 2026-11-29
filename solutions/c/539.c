// 539. Minimum Time Difference
#include "common.h"

// 忠实移植 Python：把每个时间转分钟，排序后求相邻最小差，并考虑跨午夜。
static int getMinute(char* t) {
    int h = (t[0] - '0') * 10 + (t[1] - '0');
    int m = (t[3] - '0') * 10 + (t[4] - '0');
    return h * 60 + m;
}

static int cmpInt(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

int findMinDifference(char** timePoints, int timePointsSize) {
    int* tp = (int*)malloc(sizeof(int) * timePointsSize);
    for (int i = 0; i < timePointsSize; i++) tp[i] = getMinute(timePoints[i]);
    qsort(tp, timePointsSize, sizeof(int), cmpInt);

    int mn = INT_MAX;
    for (int i = 0; i < timePointsSize - 1; i++) {
        int d = tp[i + 1] - tp[i];
        if (d < mn) mn = d;
        if (mn == 0) { free(tp); return 0; }
    }
    int wrap = 1440 + tp[0] - tp[timePointsSize - 1];
    int res = mn < wrap ? mn : wrap;
    free(tp);
    return res;
}
