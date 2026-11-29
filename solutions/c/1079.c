// 1079. Letter Tile Possibilities
#include "common.h"

// 计算给定瓷砖组合的所有可能排列数量。
// Python 用 set(permutations(tiles, i)) 去重统计各长度排列数；这里用带频次计数的
// 回溯等价地统计所有非空多重集排列的数量（结果与 Python 一致）。
static int dfs1079(int cnt[26]) {
    int res = 0;
    for (int c = 0; c < 26; c++) {
        if (cnt[c] > 0) {
            res += 1;        // 选当前字符作为序列的一个排列
            cnt[c] -= 1;
            res += dfs1079(cnt);
            cnt[c] += 1;
        }
    }
    return res;
}

int numTilePossibilities(char* tiles) {
    int cnt[26] = {0};
    for (int i = 0; tiles[i] != '\0'; i++) cnt[tiles[i] - 'a']++;
    return dfs1079(cnt);
}
