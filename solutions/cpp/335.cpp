// 335. Self Crossing
#include "common.h"

class Solution {
public:
    bool isSelfCrossing(vector<int>& x) {
        // 判断路径是否会自相交；b,c,d,e,f 滚动记录前几段长度
        int b = 0, c = 0, d = 0, e = 0, f = 0;
        for (int a : x) {
            if (d >= b && b > 0) {
                if (a >= c) return true;
                if (a >= c - e && c - e >= 0 && f >= d - b) return true;
            }
            int nb = a, nc = b, nd = c, ne = d, nf = e;
            b = nb; c = nc; d = nd; e = ne; f = nf;
        }
        return false;
    }
};
