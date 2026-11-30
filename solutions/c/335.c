// 335. Self Crossing
#include "common.h"

// 判断路径是否会自相交
bool isSelfCrossing(int* x, int xSize) {
    // b,c,d,e,f 滚动记录前几段长度，对应 Python 里的元组更新
    int b = 0, c = 0, d = 0, e = 0, f = 0;
    for (int i = 0; i < xSize; i++) {
        int a = x[i];
        // 当前段是否与前段交叉：d >= b > 0 且 (a >= c 或 交叉型)
        if (d >= b && b > 0) {
            if (a >= c) return true;
            if (a >= c - e && c - e >= 0 && f >= d - b) return true;
        }
        int nb = a; int nc = b; int nd = c; int ne = d; int nf = e;
        b = nb; c = nc; d = nd; e = ne; f = nf;
    }
    return false;
}
