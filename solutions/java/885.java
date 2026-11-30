// 885. Spiral Matrix III
import java.util.*;
class Solution {
    public int[][] spiralMatrixIII(int R, int C, int r0, int c0) {
        // 方向：上、右、下、左
        int[][] direct = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        int n = R * C;
        int[][] res = new int[n][2];
        int cnt = 0;
        res[cnt][0] = r0; res[cnt][1] = c0; cnt++; // 起点
        int l = 1, ind = 1;
        while (cnt < n) {
            for (int t = 0; t < 2; t++) { // 每层两个方向
                for (int s = 0; s < l; s++) {
                    r0 += direct[ind][0];
                    c0 += direct[ind][1];
                    if (r0 >= 0 && r0 < R && c0 >= 0 && c0 < C) {
                        res[cnt][0] = r0; res[cnt][1] = c0; cnt++;
                    }
                }
                ind = (ind + 1) % 4; // 换方向
            }
            l += 1; // 步长增加
        }
        return res;
    }
}
