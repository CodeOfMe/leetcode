// 1079. Letter Tile Possibilities
package sol

// 计算给定瓷砖组合的所有可能排列数量。
// Python 用 set(permutations(tiles, i)) 去重统计各长度排列数；这里用带频次计数的
// 回溯等价地统计所有非空多重集排列的数量（结果与 Python 一致）。
func dfs1079(cnt *[26]int) int {
	res := 0
	for c := 0; c < 26; c++ {
		if cnt[c] > 0 {
			res++ // 选当前字符作为序列的一个排列
			cnt[c]--
			res += dfs1079(cnt)
			cnt[c]++
		}
	}
	return res
}

func numTilePossibilities(tiles string) int {
	var cnt [26]int
	for i := 0; i < len(tiles); i++ {
		cnt[tiles[i]-'a']++
	}
	return dfs1079(&cnt)
}
