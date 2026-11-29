// 475. Heaters
#include "common.h"

// 对供暖器排序后，对每个房屋二分查找最近的供暖器，取最大半径
static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int findRadius(int* houses, int housesSize, int* heaters, int heatersSize) {
    qsort(heaters, heatersSize, sizeof(int), cmp_int);
    int r = 0;
    for (int i = 0; i < housesSize; i++) {
        int h = houses[i];
        // bisect_left：第一个 >= h 的位置
        int lo = 0, hi = heatersSize;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (heaters[mid] < h) lo = mid + 1; else hi = mid;
        }
        int ind = lo;
        if (ind == heatersSize) {
            int d = h - heaters[heatersSize - 1];
            if (d > r) r = d;
        } else if (ind == 0) {
            int d = heaters[0] - h;
            if (d > r) r = d;
        } else {
            int d1 = heaters[ind] - h;
            int d2 = h - heaters[ind - 1];
            int d = d1 < d2 ? d1 : d2;
            if (d > r) r = d;
        }
    }
    return r;
}
