// 1033. Moving Stones Until Consecutive
#include "common.h"
class Solution {
public:
    vector<int> numMovesStones(int a, int b, int c) {
        // 将三个数排序，方便后续计算移动次数
        vector<int> v = {a, b, c};
        sort(v.begin(), v.end());
        a = v[0]; b = v[1]; c = v[2];

        int m1 = b - 1 - a;      // a、b 之间的空位数
        int m2 = c - b - 1;      // b、c 之间的空位数

        if (a + 2 == b || b + 2 == c) {
            // 有一侧只差一步就能贴上，最少 1 步
            return {1, m1 + m2};
        }
        int n1 = (b - 1 > a) ? 1 : 0;   // 左侧需要移动的次数
        int n2 = (b + 1 < c) ? 1 : 0;   // 右侧需要移动的次数
        return {n1 + n2, m1 + m2};
    }
};
