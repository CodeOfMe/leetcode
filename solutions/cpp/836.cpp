// 836. Rectangle Overlap
#include "common.h"
class Solution {
public:
    bool isRectangleOverlap(vector<int>& rec1, vector<int>& rec2) {
        // 用 long long 防溢出（对齐 Python 无限精度）
        long long x1 = rec1[0], y1 = rec1[1], x2 = rec1[2], y2 = rec1[3];
        long long a1 = rec2[0], b1 = rec2[1], a2 = rec2[2], b2 = rec2[3];
        bool xo = (x2 - x1) + (a2 - a1) > (max(x2, a2) - min(x1, a1));
        bool yo = (y2 - y1) + (b2 - b1) > (max(y2, b2) - min(y1, b1));
        return xo && yo;
    }
};
