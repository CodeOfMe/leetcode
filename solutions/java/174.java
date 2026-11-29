// 174. Dungeon Game
import java.util.*;
class Solution {
    // 从右下角向左上角反向遍历，原地改写 dungeon 为所需最少生命值
    public int calculateMinimumHP(int[][] dungeon) {
        int m = dungeon.length, n = dungeon[0].length;
        for (int i = m - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--) {
                if (i == m - 1 && j == n - 1)
                    dungeon[i][j] = Math.max(1, 1 - dungeon[i][j]);
                else if (j == n - 1)
                    dungeon[i][j] = Math.max(1, dungeon[i + 1][j] - dungeon[i][j]);
                else if (i == m - 1)
                    dungeon[i][j] = Math.max(1, dungeon[i][j + 1] - dungeon[i][j]);
                else
                    dungeon[i][j] = Math.max(1, Math.min(dungeon[i + 1][j], dungeon[i][j + 1]) - dungeon[i][j]);
            }
        return dungeon[0][0];
    }
}
