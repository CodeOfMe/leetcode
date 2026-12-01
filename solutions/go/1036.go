// 1036. Escape a Large Maze
package sol

// packCell 把坐标 (i, j) 打包成一个 64 位整数做哈希键（坐标不超过 10^6，不会撞键）。
func packCell(i, j int) int64 {
	return int64(i)*1000000 + int64(j)
}

// canReach：从 start 出发的 BFS。blocked 至多 nblk 个格子，最多能围住 limit = nblk*(nblk-1)/2 个格子。
// 碰到 end 返回 true；访问格子数超过 limit 说明起点没被围死，返回 true；BFS 在 limit 内耗尽则被围住，返回 false。
func canReach(blocked map[int64]bool, nblk int, start, end []int) bool {
	si, sj := start[0], start[1]
	ti, tj := end[0], end[1]
	if si == ti && sj == tj {
		return true
	}

	limit := nblk * (nblk - 1) / 2 // 最多能被围住的格子数

	q := []int64{packCell(si, sj)}
	vis := map[int64]bool{packCell(si, sj): true}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		i := int(cur / 1000000)
		j := int(cur % 1000000)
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
			k := packCell(x, y)
			if vis[k] || blocked[k] {
				continue
			}
			if x == ti && y == tj {
				return true // 到达终点
			}
			vis[k] = true
			if len(vis) > limit {
				return true // 没被围死
			}
			q = append(q, k)
		}
	}
	return false // BFS 在 limit 内耗尽，被围住
}

func isEscapePossible(blocked [][]int, source []int, target []int) bool {
	if len(blocked) == 0 {
		return true // 没有被阻塞的格子，直接可达
	}
	bset := map[int64]bool{}
	for _, b := range blocked {
		bset[packCell(b[0], b[1])] = true
	}
	nblk := len(bset) // 去重后的 blocked 数量
	return canReach(bset, nblk, source, target) && canReach(bset, nblk, target, source)
}
