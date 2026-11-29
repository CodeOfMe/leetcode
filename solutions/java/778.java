// 778. Swim in Rising Water
import java.util.*;
class Solution {
    public int swimInWater(int[][] grid) {
        // 使用最小堆解决游泳问题：从起点开始，每次选择当前高度最小且未访问过的格子。
        int n = grid.length;
        int res = 0;
        boolean[][] visited = new boolean[n][n];
        // 堆元素为 {高度, i, j}，按高度（下标 0）排序
        PriorityQueue<int[]> heap = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        heap.offer(new int[]{grid[0][0], 0, 0});
        visited[0][0] = true;

        int[][] dirs = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        while (!heap.isEmpty()) {
            int[] cur = heap.poll();
            int d = cur[0], i = cur[1], j = cur[2];
            // 更新路径上的最大高度
            if (d > res) res = d;
            // 到达终点
            if (i == n - 1 && j == n - 1) return res;
            // 遍历相邻格子，未访问且在网格范围内则入堆
            for (int[] dir : dirs) {
                int x = i + dir[0], y = j + dir[1];
                if (0 <= x && x < n && 0 <= y && y < n && !visited[x][y]) {
                    visited[x][y] = true;
                    heap.offer(new int[]{grid[x][y], x, y});
                }
            }
        }
        return res;
    }
}
