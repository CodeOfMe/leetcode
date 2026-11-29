// 728. Self Dividing Numbers
#include "common.h"

// 判断 num 是否为自除数：能被它包含的每一位数整除（且每一位非 0）
static bool isSelfDividing(int num) {
    int x = num;
    while (x > 0) {
        int d = x % 10;
        if (d == 0 || num % d != 0) return false;
        x /= 10;
    }
    return true;
}

int* selfDividingNumbers(int left, int right, int* returnSize) {
    // 收集区间 [left, right] 内所有自除数
    int* res = (int*)malloc(sizeof(int) * (right - left + 1));
    int n = 0;
    for (int num = left; num <= right; num++) {
        if (isSelfDividing(num)) res[n++] = num;
    }
    *returnSize = n;
    return res;
}
