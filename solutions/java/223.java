// 223. Rectangle Area
import java.util.*;

class Solution {
    public int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
        // 计算每个矩形的宽度和高度
        int widthA = Math.abs(ax1 - ax2);
        int heightA = Math.abs(ay1 - ay2);
        int widthB = Math.abs(bx1 - bx2);
        int heightB = Math.abs(by1 - by2);

        // 计算重叠部分的宽度和高度
        int overlapWidth = Math.max(Math.min(ax2, bx2) - Math.max(ax1, bx1), 0);
        int overlapHeight = Math.max(Math.min(ay2, by2) - Math.max(ay1, by1), 0);

        // 如果没有重叠，交集面积为 0
        int intersectionArea = (overlapWidth > 0 && overlapHeight > 0)
                ? overlapWidth * overlapHeight
                : 0;

        // 总面积减去交集面积得到不重叠部分的面积
        return widthA * heightA + widthB * heightB - intersectionArea;
    }
}
