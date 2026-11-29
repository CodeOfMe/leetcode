// 1036. Escape a Large Maze
package sol

// packCell 把坐标 (i, j) 打包成一个 64 位整数做哈希键（坐标不超过 10^6，不会撞键）。
func packCell(i, j int) int64 {
	return int64(i)*1000000 + int64(j)
}

// canReach：从 start 出发的分层 BFS，最多扩展 len(blocked) 层。
// 某一层里碰到 end 就返回 true；层数耗尽或队列空仍未碰到就返回 false。
// 注意（忠实移植 Python 原题解的结果）：Python 里 while 被 break 时 check 返回
// None（假值），并没有按 LeetCode 官方解法那样再 return True，所以「没被围住」
// 的用例（如官方示例 3）会判成 false。这里行为与 python3/1036.py 完全一致。
func canReach(blocked map[int64]bool, start, end []int) bool {
	si, sj := start[0], start[1]
	ti, tj := end[0], end[1]

	level := 0
	q := []int64{packCell(si, sj)}
	vis := map[int64]bool{}
	for len(q) > 0 {
		layerSize := len(q) // 本层处理的个数
		for cnt := 0; cnt < layerSize; cnt++ {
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
				k := packCell(x, y)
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
		bset[packCell(b[0], b[1])] = true
	}
	return canReach(bset, source, target) && canReach(bset, target, source)
}
