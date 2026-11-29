// 782. Transform to Chessboard
import java.util.*;
class Solution {
    // 最少移动把棋盘变成标准国际象棋排列，无法完成返回 -1
    public int movesToChessboard(int[][] b) {
        int N = b.length;

        // 检查对角线元素：任意 2x2 的异或必须为 0，否则不满足要求
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if ((b[0][0] ^ b[i][0] ^ b[0][j] ^ b[i][j]) != 0) return -1;

        // 第 0 行与第 0 列的棋子数都必须在 [N/2, (N+1)/2] 内
        int rowSum = 0, colSum = 0;
        for (int j = 0; j < N; j++) rowSum += b[0][j];
        for (int i = 0; i < N; i++) colSum += b[i][0];
        if (rowSum < N / 2 || rowSum > (N + 1) / 2) return -1;
        if (colSum < N / 2 || colSum > (N + 1) / 2) return -1;

        // 统计第 0 行、第 0 列中已符合标准排列 (值 == i%2) 的元素个数
        int col = 0, row = 0;
        for (int i = 0; i < N; i++) if (b[0][i] == i % 2) col++;
        for (int i = 0; i < N; i++) if (b[i][0] == i % 2) row++;

        if (N % 2 == 1) {
            // 奇数：col/row 必须与 N 同奇偶，否则翻转到另一侧
            if (col % 2 == 1) col = N - col;
            if (row % 2 == 1) row = N - row;
        } else {
            // 偶数：两种标准排列取更省的一侧
            col = Math.min(N - col, col);
            row = Math.min(N - row, row);
        }
        return (col + row) / 2;
    }
}
