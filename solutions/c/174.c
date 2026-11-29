// 174. Dungeon Game
#include "common.h"

// 从右下角向左上角反向遍历，dp 表示进入该格前所需的最少生命值
int calculateMinimumHP(int** dungeon, int dungeonSize, int* dungeonColSize) {
    int m = dungeonSize, n = dungeonColSize[0];
    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            if (i == m - 1 && j == n - 1)
                dungeon[i][j] = fmax(1, 1 - dungeon[i][j]);
            else if (j == n - 1)
                dungeon[i][j] = fmax(1, dungeon[i + 1][j] - dungeon[i][j]);
            else if (i == m - 1)
                dungeon[i][j] = fmax(1, dungeon[i][j + 1] - dungeon[i][j]);
            else
                dungeon[i][j] = fmax(1, fmin(dungeon[i + 1][j], dungeon[i][j + 1]) - dungeon[i][j]);
        }
    }
    return dungeon[0][0];
}
