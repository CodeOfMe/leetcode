// 733. Flood Fill
#include "common.h"

int** floodFill(int** image, int imageSize, int* imageColSize, int sr, int sc, int newColor, int* returnSize, int** returnColumnSizes) {
    // 获取初始颜色和图片尺寸
    int old = image[sr][sc];
    int m = imageSize, n = imageColSize[0];

    if (old != newColor) {  // 初始颜色不等于新颜色时才填充
        // 用动态数组模拟队列，存放编码后的坐标 i * n + j
        int* q = (int*)malloc(sizeof(int) * m * n);
        int head = 0, tail = 0;
        q[tail++] = sr * n + sc;  // 初始化队列
        int dx[4] = {-1, 1, 0, 0};
        int dy[4] = {0, 0, -1, 1};

        while (head < tail) {  // 队列非空时循环
            int v = q[head++];
            int i = v / n, j = v % n;
            image[i][j] = newColor;  // 当前位置更新为新颜色

            for (int d = 0; d < 4; d++) {  // 遍历四个方向
                int x = i + dx[d], y = j + dy[d];
                if (x >= 0 && x < m && y >= 0 && y < n && image[x][y] == old)
                    q[tail++] = x * n + y;  // 符合条件的位置入队
            }
        }
        free(q);
    }

    *returnSize = imageSize;
    *returnColumnSizes = imageColSize;
    return image;  // 返回填充后的图像
}
