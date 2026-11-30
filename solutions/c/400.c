// 400. Nth Digit of a Number
#include "common.h"

// 按位数分组：1 位有 9 个、2 位有 90 个……逐组减去，定位到目标数字所在的位数区间，
// 再算出具体数字并取出对应位上的字符。size*step 可能超过 int，用 long long。
int findNthDigit(int n) {
    long long start = 1, size = 1, step = 9;
    long long nn = n;
    while (nn > size * step) {
        nn -= size * step;
        size += 1; step *= 10; start *= 10;
    }
    long long num = start + (nn - 1) / size;   // 目标数字本身
    int idx = (int)((nn - 1) % size);          // 在该数字字符串里的下标
    char buf[32];
    sprintf(buf, "%lld", num);
    return buf[idx] - '0';
}
