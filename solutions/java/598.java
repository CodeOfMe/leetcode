// 598. Range Addition II
import java.util.*;

class Solution {
    public int maxCount(int m, int n, int[][] ops) {
        if (ops.length == 0) {
            // 如果没有操作，返回整个矩阵的大小
            return m * n;
        }
        int minRow = ops[0][0], minCol = ops[0][1]; // 操作中的最小行数和最小列数
        for (int[] op : ops) {
            minRow = Math.min(minRow, op[0]);
            minCol = Math.min(minCol, op[1]);
        }
        // 最大可能的小矩形个数为：最小行数 * 最小列数
        return minRow * minCol;
    }
}
