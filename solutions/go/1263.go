// 1263. Minimum Moves to Move a Box to Their Target Location
package sol

import "container/heap"

// A* 节点：f = moves + 启发式，状态含人物与箱子位置
type boxNode struct{ f, moves, px, py, bx, by int }
type boxHeap []boxNode

func (h boxHeap) Len() int           { return len(h) }
func (h boxHeap) Less(i, j int) bool { return h[i].f < h[j].f }
func (h boxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *boxHeap) Push(x interface{}) { *h = append(*h, x.(boxNode)) }
func (h *boxHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

// A* 搜索：状态为 (人物位置, 箱子位置)，启发式为箱子到目标的曼哈顿距离
func minPushBox(grid [][]byte) int {
	m, n := len(grid), len(grid[0])
	var tX, tY, bX, bY, pX, pY int
	for r := 0; r < m; r++ {
		for c := 0; c < n; c++ {
			switch grid[r][c] {
			case 'T':
				tX, tY = r, c
			case 'B':
				bX, bY = r, c
			case 'S':
				pX, pY = r, c
			}
		}
	}

	heuristic := func(bx, by int) int {
		d1, d2 := tX-bx, tY-by
		if d1 < 0 {
			d1 = -d1
		}
		if d2 < 0 {
			d2 = -d2
		}
		return d1 + d2
	}

	h := &boxHeap{{heuristic(bX, bY), 0, pX, pY, bX, bY}}
	heap.Init(h)
	visited := map[[4]int]bool{}
	dirs := [4][2]int{{0, 1}, {1, 0}, {-1, 0}, {0, -1}}

	for h.Len() > 0 {
		cur := heap.Pop(h).(boxNode)
		if cur.bx == tX && cur.by == tY {
			return cur.moves
		}
		key := [4]int{cur.px, cur.py, cur.bx, cur.by}
		if visited[key] {
			continue
		}
		visited[key] = true
		for _, d := range dirs {
			dx, dy := d[0], d[1]
			npX, npY := cur.px+dx, cur.py+dy
			if npX < 0 || npX >= m || npY < 0 || npY >= n || grid[npX][npY] == '#' {
				continue
			}
			nbX, nbY := cur.bx, cur.by
			if npX == cur.bx && npY == cur.by {
				nbX, nbY = cur.bx+dx, cur.by+dy
				if nbX < 0 || nbX >= m || nbY < 0 || nbY >= n || grid[nbX][nbY] == '#' {
					continue
				}
				nm := cur.moves + 1
				heap.Push(h, boxNode{nm + heuristic(nbX, nbY), nm, npX, npY, nbX, nbY})
			} else {
				heap.Push(h, boxNode{cur.moves + heuristic(cur.bx, cur.by), cur.moves, npX, npY, cur.bx, cur.by})
			}
		}
	}
	return -1
}
