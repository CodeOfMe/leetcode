// 1036. Escape a Large Maze
package sol

// 坐标打包成一个 64 位整数做哈希键：i*1000000 + j（坐标不超过 10^6）。
func key2(i, j int) int64 {
	return int64(i)*1000000 + int64(j)
}

// check：从 start 出发的分层 BFS，最多扩展 len(blocked) 层。
// 某一层里碰到 end 就返回 true；层数耗尽或队列空仍未碰到就返回 false。
func check(blocked map[int64]bool, start, end []int) bool {
	si, sj := start[0], start[1]
	ti, tj := end[0], end[1]

	level := 0
	q := []int64{key2(si, sj)}
	vis := map[int64]bool{}
	for len(q) > 0 {
		layerSize := len(q) // 本层处理的个数
		for _ := range layerSize {
			cur := q[0]
			q = q[1:]
			i := int(cur / 1000000)
			j := int(cur % 1000000)
			if i == ti && j == tj {
				return true // 到达终点
			}
			for d := 0; d < 4; d++ {
				x, y := i, j
				if d == 0 {
					x++
				} else if d == 1 {
					x--
				} else if d == 2 {
					y++
				} else {
					y--
				}
				if x < 0 || x >= 1000000 || y < 0 || y >= 1000000 {
					continue
				}
				k := key2(x, y)
				if vis[k] || blocked[k] {
					continue
				}
				vis[k] = true
				q = append(q, k)
			}
		}
		level++
		if level == len(blocked) {
			break // 步数达到 blocked 数量，提前终止
		}
	}
	return false // 队列空（或层数耗尽）都没到终点
}

func isEscapePossible(blocked [][]int, source []int, target []int) bool {
	if len(blocked) == 0 {
		return true // 没有被阻塞的格子，直接可达
	}
	bset := map[int64]bool{}
	for _, b := range blocked {
		bset[key2(b[0], b[1])] = true
	}
	return check(bset, source, target) && check(bset, target, source)
}
