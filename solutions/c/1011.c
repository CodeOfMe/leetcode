// 1011. Capacity To Ship Packages Within D Days
#include "common.h"

// 检查最大载重 mx 是否可行，返回所需天数（对应 Python 内部 check 函数）
static int check(int* weights, int weightsSize, int mx) {
    int days = 1, cur = 0;
    for (int i = 0; i < weightsSize; i++) {
        int w = weights[i];
        if (cur + w <= mx) {
            cur += w;
        } else {
            days += 1;
            cur = w;
        }
    }
    return days;
}

int shipWithinDays(int* weights, int weightsSize, int D) {
    int mx = INT_MIN, sum = 0;
    for (int i = 0; i < weightsSize; i++) {
        if (weights[i] > mx) mx = weights[i];
        sum += weights[i];
    }
    int l = mx, r = sum;
    while (l < r) {
        int mid = l + (r - l) / 2;
        int days = check(weights, weightsSize, mid);
        if (days <= D) r = mid;
        else l = mid + 1;
    }
    return r;
}
