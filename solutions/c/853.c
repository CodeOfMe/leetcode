// 853. Car Fleet
#include "common.h"

// 按位置排序后从最靠近 target 的车开始统计车队数量
typedef struct { double pos, spd; } Car853;

static int cmpCar(const void* a, const void* b) {
    double x = ((const Car853*)a)->pos, y = ((const Car853*)b)->pos;
    return x < y ? -1 : (x > y ? 1 : 0);
}

int carFleet(int target, int* position, int positionSize, int* speed, int speedSize) {
    int n = positionSize;
    Car853* cars = (Car853*)malloc(sizeof(Car853) * n);
    for (int i = 0; i < n; i++) {
        cars[i].pos = position[i];
        cars[i].spd = speed[i];
    }
    qsort(cars, n, sizeof(Car853), cmpCar);

    int res = 0;
    // 从后往前（从最靠近 target 的车）遍历，每遇到不能追上前车的车就形成一个新车队
    int i = n - 1;
    while (i >= 0) {
        double cur = cars[i].pos, curspd = cars[i].spd;
        res++;
        i--;
        // 后车能在 cur 车到达 target 前追上则归为同一车队（cur 固定为参考）
        while (i >= 0 &&
               (cars[i].spd - curspd) * (target - cur) / curspd >= cur - cars[i].pos) {
            i--;
        }
    }
    free(cars);
    return res;
}
