// 1033. Moving Stones Until Consecutive
#include "common.h"

// 把三个位置排成 a <= b <= c，方便后面计算
static void sort3(int* a, int* b, int* c) {
    int t;
    if (*a > *b) { t = *a; *a = *b; *b = t; }
    if (*b > *c) { t = *b; *b = *c; *c = t; }
    if (*a > *b) { t = *a; *a = *b; *b = t; }
}

int* numMovesStones(int a, int b, int c, int* returnSize) {
    sort3(&a, &b, &c);

    int m1 = b - 1 - a;   // a 与 b 之间的空位数
    int m2 = c - b - 1;   // b 与 c 之间的空位数

    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    res[1] = m1 + m2;     // 最大次数：每次只把端点石头往里挪一格

    // 只要有一侧只差一个空位，就能一步把端点石头补到中间，最小次数为 1
    if (a + 2 == b || b + 2 == c) {
        res[0] = 1;
        return res;
    }

    int n1 = (b - 1 > a) ? 1 : 0;   // 左侧还有空位则需要一次移动
    int n2 = (b + 1 < c) ? 1 : 0;   // 右侧还有空位则需要一次移动
    res[0] = n1 + n2;
    return res;
}
