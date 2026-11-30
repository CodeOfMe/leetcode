// 52. N-Queens II
import java.util.*;
class Solution {
    private int n;
    private int res;
    private int[] l;
    private int[] r;
    private int[] m;

    public int totalNQueens(int n) {
        // dfs 计算 n×n 棋盘上互不冲突的皇后放置方法总数
        this.n = n;
        this.res = 0;
        this.l = new int[n];
        this.r = new int[n];
        this.m = new int[n];
        dfs(0);
        return res;
    }

    // i 当前行索引，l/r 左右斜线掩码，m 列占用状态
    private void dfs(int i) {
        if (i == n) {
            res += 1;
            return;
        }
        // 更新左斜线掩码状态：整体左移并补 0
        for (int j = 0; j < n - 1; j++) l[j] = l[j + 1];
        l[n - 1] = 0;
        // 更新右斜线掩码状态：整体右移并补 0
        for (int j = n - 1; j > 0; j--) r[j] = r[j - 1];
        r[0] = 0;

        for (int j = 0; j < n; j++) {
            if (m[j] == 0 && l[j] == 0 && r[j] == 0) {
                m[j] = l[j] = r[j] = 1;
                dfs(i + 1);
                m[j] = l[j] = r[j] = 0;
            }
        }
    }
}
