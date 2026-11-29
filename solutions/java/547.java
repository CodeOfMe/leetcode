// 547. Number of Provinces
import java.util.*;
class Solution {
    // 忠实移植 Python：用矩阵对角线 m[i][i] 当"是否已访问"标记，深度优先探索朋友圈。
    int[][] gM;
    int gN;

    void explore(int i) {
        gM[i][i] = 0;
        for (int j = 0; j < gN; j++) {
            if (i != j && gM[i][j] == gM[j][j] && gM[j][j] == 1) {
                explore(j);
            }
        }
    }

    public int findCircleNum(int[][] isConnected) {
        gM = isConnected;
        gN = isConnected.length;
        int res = 0;
        for (int i = 0; i < gN; i++) {
            if (gM[i][i] == 1) {
                explore(i);
                res++;
            }
        }
        return res;
    }
}
