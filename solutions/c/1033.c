// 1033. Moving Stones Until Consecutive
#include "common.h"

// 返回 {最少移动次数, 最多移动次数}
int* numMovesStones(int a, int b, int c, int* returnSize) {
    // 将三个数排序，方便后续计算移动次数
    int x[3] = {a, b, c};
    for (int i = 0; i < 2; i++)
        for (int j = i + 1; j < 3; j++)
            if (x[j] < x[i]) { int t = x[i]; x[i] = x[j]; x[j] = t; }
    a = x[0]; b = x[1]; c = x[2];

    int m1 = b - 1 - a;      // a、b 之间的空位数
    int m2 = c - b - 1;      // b、c 之间的空位数

    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;

    if (a + 2 == b || b + 2 == c) {
        // 有一侧只差一步就能贴上，最少 1 步
        res[0] = 1; res[1] = m1 + m2;
        return res;
    }
    int n1 = (b - 1 > a) ? 1 : 0;   // 左侧需要移动的次数
    int n2 = (b + 1 < c) ? 1 : 0;   // 右侧需要移动的次数
    res[0] = n1 + n2;
    res[1] = m1 + m2;
    return res;
}
