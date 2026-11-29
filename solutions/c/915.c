// 915. Partition Array into Disjoint Intervals
#include "common.h"

int partitionDisjoint(int* A, int ASize) {
    // lMax[i] 为左端到 i 的最大值，rMin[i] 为 i 到右端的最小值，
    // 找第一个满足 lMax[i] <= rMin[i+1] 的分区点
    int* lMax = (int*)malloc(sizeof(int) * ASize);
    int* rMin = (int*)malloc(sizeof(int) * ASize);
    int mx = INT_MIN, mn = INT_MAX;
    for (int i = 0; i < ASize; i++) { if (A[i] > mx) mx = A[i]; lMax[i] = mx; }
    for (int i = ASize - 1; i >= 0; i--) { if (A[i] < mn) mn = A[i]; rMin[i] = mn; }
    int ans = ASize;
    for (int i = 0; i < ASize - 1; i++) {
        if (lMax[i] <= rMin[i + 1]) { ans = i + 1; break; }
    }
    free(lMax); free(rMin);
    return ans;
}
