// 174. Dungeon Game
#include "common.h"
class Solution {
public:
    // 从右下角向左上角反向遍历，原地改写 dungeon 为所需最少生命值
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        for (int i = m - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--) {
                if (i == m - 1 && j == n - 1)
                    dungeon[i][j] = max(1, 1 - dungeon[i][j]);
                else if (j == n - 1)
                    dungeon[i][j] = max(1, dungeon[i + 1][j] - dungeon[i][j]);
                else if (i == m - 1)
                    dungeon[i][j] = max(1, dungeon[i][j + 1] - dungeon[i][j]);
                else
                    dungeon[i][j] = max(1, min(dungeon[i + 1][j], dungeon[i][j + 1]) - dungeon[i][j]);
            }
        return dungeon[0][0];
    }
};
