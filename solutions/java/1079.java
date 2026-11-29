// 1079. Letter Tile Possibilities
import java.util.*;
class Solution {
    // 计算给定瓷砖组合的所有可能排列数量。
    // Python 用 set(permutations(tiles, i)) 去重统计各长度排列数；这里用带频次计数的
    // 回溯等价地统计所有非空多重集排列的数量（结果与 Python 一致）。
    int dfs(int[] cnt) {
        int res = 0;
        for (int c = 0; c < 26; c++) {
            if (cnt[c] > 0) {
                res += 1;        // 选当前字符作为序列的一个排列
                cnt[c] -= 1;
                res += dfs(cnt);
                cnt[c] += 1;
            }
        }
        return res;
    }

    public int numTilePossibilities(String tiles) {
        int[] cnt = new int[26];
        for (char t : tiles.toCharArray()) cnt[t - 'a']++;
        return dfs(cnt);
    }
}
