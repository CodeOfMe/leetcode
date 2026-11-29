// 1079. Letter Tile Possibilities
impl Solution {
    // 计算给定瓷砖组合的所有可能排列数量。
    // Python 用 set(permutations(tiles, i)) 去重统计各长度排列数；这里用带频次计数的
    // 回溯等价地统计所有非空多重集排列的数量（结果与 Python 一致）。
    fn dfs(cnt: &mut [i32; 26]) -> i32 {
        let mut res = 0;
        for c in 0..26 {
            if cnt[c] > 0 {
                res += 1; // 选当前字符作为序列的一个排列
                cnt[c] -= 1;
                res += Self::dfs(cnt);
                cnt[c] += 1;
            }
        }
        res
    }

    pub fn num_tile_possibilities(tiles: String) -> i32 {
        let mut cnt = [0i32; 26];
        for &t in tiles.as_bytes() {
            cnt[(t - b'a') as usize] += 1;
        }
        Self::dfs(&mut cnt)
    }
}
