// 401. Binary Watch
#include "common.h"

// 遍历小时 0..11 与分钟 0..59，统计两者二进制里 1 的个数之和，
// 等于 num 的组合格式化成 "h:mm" 加入结果。
static int popcount(int x) {
    int c = 0;
    while (x) { c += x & 1; x >>= 1; }
    return c;
}

char** readBinaryWatch(int num, int* returnSize) {
    char** res = (char**)malloc(sizeof(char*) * 720);
    *returnSize = 0;
    for (int h = 0; h < 12; h++) {
        for (int m = 0; m < 60; m++) {
            if (popcount(h) + popcount(m) == num) {
                char* s = (char*)malloc(6);
                sprintf(s, "%d:%02d", h, m);
                res[(*returnSize)++] = s;
            }
        }
    }
    return res;
}
