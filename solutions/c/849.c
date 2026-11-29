// 849. Maximize Distance to Closest Person
#include "common.h"

// d[i] 记录空位 i 到最近的人的距离（-1 表示尚未记录），最后取最大值
int maxDistToClosest(int* seats, int seatsSize) {
    int n = seatsSize;
    int* d = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) d[i] = -1;

    int l = 0, left = 0;
    // 正向遍历：记录到左侧最近的人的距离
    for (int i = 0; i < n; i++) {
        if (!seats[i]) {
            if (left) d[i] = ++l;
        } else {
            l = 0;
            left = 1;
        }
    }

    int r = 0, right = 0;
    // 反向遍历：若右侧更近则覆盖
    for (int i = n - 1; i >= 0; i--) {
        if (!seats[i]) {
            if (right && (d[i] == -1 || d[i] > r)) d[i] = ++r;
        } else {
            r = 0;
            right = 1;
        }
    }

    int ans = 0;
    for (int i = 0; i < n; i++) if (d[i] > ans) ans = d[i];
    free(d);
    return ans;
}
