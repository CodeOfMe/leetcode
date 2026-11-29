// 836. Rectangle Overlap
import java.util.*;
class Solution {
    public boolean isRectangleOverlap(int[] rec1, int[] rec2) {
        // 用 long 防溢出（对齐 Python 无限精度）
        long x1 = rec1[0], y1 = rec1[1], x2 = rec1[2], y2 = rec1[3];
        long a1 = rec2[0], b1 = rec2[1], a2 = rec2[2], b2 = rec2[3];
        boolean xo = (x2 - x1) + (a2 - a1) > (Math.max(x2, a2) - Math.min(x1, a1));
        boolean yo = (y2 - y1) + (b2 - b1) > (Math.max(y2, b2) - Math.min(y1, b1));
        return xo && yo;
    }
}
