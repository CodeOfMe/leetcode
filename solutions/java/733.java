// 733. Flood Fill
import java.util.*;
class Solution {
    public int[][] floodFill(int[][] image, int sr, int sc, int newColor) {
        // 获取初始颜色和图片尺寸 - Initial color and dimensions of the image
        int old = image[sr][sc], m = image.length, n = image[0].length;

        if (old != newColor) { // 如果初始颜色不等于新颜色，进行填充操作
            Deque<int[]> q = new ArrayDeque<>();
            q.offer(new int[]{sr, sc}); // 初始化队列 - Initialize queue with starting position
            while (!q.isEmpty()) { // 当队列不为空时循环
                int[] p = q.poll(); // 弹出队列中的元素
                int i = p[0], j = p[1];
                image[i][j] = newColor; // 将当前位置的颜色更新为新颜色

                int[][] dirs = {{i - 1, j}, {i + 1, j}, {i, j - 1}, {i, j + 1}};
                for (int[] d : dirs) { // 遍历四个方向
                    int x = d[0], y = d[1];
                    if (x >= 0 && x < m && y >= 0 && y < n && image[x][y] == old) { // 检查边界条件和颜色是否匹配
                        q.offer(new int[]{x, y}); // 将符合条件的位置加入队列
                    }
                }
            }
        }

        return image; // 返回填充后的图像
    }
}
