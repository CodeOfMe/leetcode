// 1033. Moving Stones Until Consecutive
#include "common.h"
class Solution {
public:
    vector<int> numMovesStones(int a, int b, int c) {
        // 排序，保证 a <= b <= c
        if (a > b) swap(a, b);
        if (b > c) swap(b, c);
        if (a > b) swap(a, b);

        int m1 = b - 1 - a;   // a 与 b 之间的空位数
        int m2 = c - b - 1;   // b 与 c 之间的空位数

        // 有一侧只差一个空位时，一步即可补齐，最小次数为 1
        if (a + 2 == b || b + 2 == c) return {1, m1 + m2};

        int n1 = (b - 1 > a) ? 1 : 0;   // 左侧有空位则需要一次移动
        int n2 = (b + 1 < c) ? 1 : 0;   // 右侧有空位则需要一次移动
        return {n1 + n2, m1 + m2};
    }
};
