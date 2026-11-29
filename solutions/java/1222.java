// 1222. Queens That Can Attack the King
import java.util.*;
class Solution {
    // dfs：从 (r,c) 出发沿方向 (dr,dc) 前进，遇到的第一个皇后即为可攻击者
    void dfs(int dr, int dc, int r, int c, Set<Integer> q, List<List<Integer>> res) {
        // 确保在棋盘范围内
        while (r >= 0 && r <= 7 && c >= 0 && c <= 7) {
            if (q.contains(r * 8 + c)) { // 检查当前位置是否是皇后的位置
                res.add(Arrays.asList(r, c)); // 添加结果并结束搜索
                break;
            }
            r += dr; // 向指定方向移动一行
            c += dc; // 向指定方向移动一列
        }
    }

    public List<List<Integer>> queensAttacktheKing(int[][] queens, int[] king) {
        // 将所有皇后的坐标编码进集合 q 以 O(1) 时间复杂度查找
        Set<Integer> q = new HashSet<>();
        for (int[] v : queens) q.add(v[0] * 8 + v[1]);

        List<List<Integer>> res = new ArrayList<>(); // 存储结果

        // 遍历 8 个可能的方向，从 king 的位置开始搜索
        int[][] dirs = {{-1,-1},{-1,0},{-1,1},{0,1},{1,1},{1,0},{1,-1},{0,-1}};
        for (int[] d : dirs) {
            dfs(d[0], d[1], king[0], king[1], q, res);
        }
        return res;
    }
}
