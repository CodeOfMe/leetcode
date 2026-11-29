// 875. Koko Eating Bananas
#include "common.h"

// 二分查找最小吃香蕉速度
double ceilDiv875(int p, int mid) { return (p + mid - 1) / mid; }

int minEatingSpeed(int* piles, int pilesSize, int h) {
    // 排序便于取最大值（Python 版先排序再取 max）
    for (int i = 1; i < pilesSize; i++) {
        int v = piles[i], j = i - 1;
        while (j >= 0 && piles[j] > v) { piles[j + 1] = piles[j]; j--; }
        piles[j + 1] = v;
    }
    int l = 1, r = piles[pilesSize - 1];
    while (l <= r) {
        int mid = (l + r) / 2;
        // 当前速度下吃完所有香蕉需要的时间
        long long hh = 0;
        for (int i = 0; i < pilesSize; i++) hh += (piles[i] + mid - 1) / mid;
        if (hh > h) {
            l = mid + 1;         // 时间超过 H，需要更快
        } else if (hh < h) {
            r = mid - 1;         // 时间少于 H，可以慢一些
        } else {
            return mid;          // 恰好等于 H，直接返回
        }
    }
    return l;
}
