// 1052. Grumpy Bookstore Owner
#include "common.h"

// 滑动窗口：dif 表示把长度为 x 的窗口内的 grumpy 时段变为不生气能多满足的顾客数，
// mx 取窗口最大增益；答案 = 本来就不生气的满足数 + 最大增益。
int maxSatisfied(int* customers, int customersSize, int* grumpy, int grumpySize, int x) {
    int n = customersSize;
    int dif = 0, mx = 0;
    for (int j = 0; j < x && j < n; j++) {
        int v = customers[j] * grumpy[j];
        dif += v; mx += v;
    }
    for (int j = x; j < n; j++) {
        dif += customers[j] * grumpy[j] - customers[j - x] * grumpy[j - x];
        if (dif > mx) mx = dif;
    }
    int base = 0;
    for (int j = 0; j < n; j++)
        if (grumpy[j] == 0) base += customers[j];
    return base + mx;
}
