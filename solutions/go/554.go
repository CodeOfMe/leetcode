// 554. Brick Wall
package sol

// 统计每行砖块边界点（不含墙末尾）出现次数，穿过边界最多的竖线即最少穿砖数
// 结果 = 墙高 m - 最大边界点数
func leastBricks(wall [][]int) int {
	cnt := map[int]int{}
	m := len(wall)
	mx := 0
	for _, row := range wall {
		x := 0
		// 每行去掉末尾边界（墙末尾不算内部边界点）
		for j := 0; j+1 < len(row); j++ {
			x += row[j]
			cnt[x]++
			if cnt[x] > mx {
				mx = cnt[x]
			}
		}
	}
	return m - mx // 总高度减去最大边界点数
}
