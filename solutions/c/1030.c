// 1030. Matrix Cells in Distance Order
#include "common.h"

// 从 (r0,c0) 做逐层 BFS，天然按曼哈顿距离不递减输出。
int** allCellsDistOrder(int R, int C, int r0, int c0, int* returnSize, int** returnColumnSizes) {
    int total = R * C;
    int** res = (int**)malloc(sizeof(int*) * total);
    for (int i = 0; i < total; i++) res[i] = (int*)malloc(sizeof(int) * 2);

    char* seen = (char*)calloc(total, sizeof(char));
    int* queue = (int*)malloc(sizeof(int) * total);
    int head = 0, tail = 0, cnt = 0;

    queue[tail++] = r0 * C + c0;
    seen[r0 * C + c0] = 1;

    while (head < tail) {
        int layer_end = tail;                 // 当前层结束位置
        while (head < layer_end) {
            int cell = queue[head++];
            int i = cell / C, j = cell % C;
            res[cnt][0] = i; res[cnt][1] = j; cnt++;
            int dx[4] = {i - 1, i + 1, i, i};
            int dy[4] = {j, j, j + 1, j - 1};   // 与 Python 同序：上、下、右、左
            for (int k = 0; k < 4; k++) {
                int x = dx[k], y = dy[k];
                if (x >= 0 && x < R && y >= 0 && y < C && !seen[x * C + y]) {
                    seen[x * C + y] = 1;
                    queue[tail++] = x * C + y;
                }
            }
        }
    }

    *returnSize = total;
    *returnColumnSizes = (int*)malloc(sizeof(int) * total);
    for (int i = 0; i < total; i++) (*returnColumnSizes)[i] = 2;
    free(seen);
    free(queue);
    return res;
}
