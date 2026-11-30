// 407. Trapping Rain Water II
import java.util.*;

class Solution {
    // 计算给定高度地图中的雨水量
    public int trapRainWater(int[][] heightMap) {
        int m = heightMap.length;
        int n = (m > 0) ? heightMap[0].length : 0;
        if (m < 3 || n < 3) return 0;

        // 小根堆，按高度排序：元素为 {高度, i, j}
        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> a[0] - b[0]);
        int trapped = 0;

        // 将外圈的格子加入堆中，并标记为已访问（-1）
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                    pq.offer(new int[]{heightMap[i][j], i, j});
                    heightMap[i][j] = -1;
                }
            }
        }

        int[] dx = {1, -1, 0, 0};
        int[] dy = {0, 0, 1, -1};

        // 处理堆中的每一个格子
        while (!pq.isEmpty()) {
            int[] cur = pq.poll();
            int h = cur[0], i = cur[1], j = cur[2];
            for (int d = 0; d < 4; d++) {
                int x = i + dx[d], y = j + dy[d];
                // 检查是否为内部格子且未访问
                if (x > 0 && x < m - 1 && y > 0 && y < n - 1 && heightMap[x][y] != -1) {
                    // 计算并累加能存储的水量
                    trapped += Math.max(h - heightMap[x][y], 0);
                    // 将当前格子加入堆中（边界取较大者）
                    pq.offer(new int[]{Math.max(heightMap[x][y], h), x, y});
                    heightMap[x][y] = -1; // 标记为已访问
                }
            }
        }
        return trapped;
    }
}
