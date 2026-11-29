// 778. Swim in Rising Water
package sol

import "container/heap"

// swimCell 堆元素：水位 d 与坐标 (i, j)
type swimCell struct {
	d, i, j int
}

type swimHeap []swimCell

func (h swimHeap) Len() int            { return len(h) }
func (h swimHeap) Less(i, j int) bool  { return h[i].d < h[j].d }
func (h swimHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *swimHeap) Push(x interface{}) { *h = append(*h, x.(swimCell)) }
func (h *swimHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

func swimInWater(grid [][]int) int {
	// 用最小堆解决游泳问题：从起点开始，每次取当前水位最低且未访问的格子。
	n := len(grid)
	visited := map[[2]int]bool{}
	h := &swimHeap{{d: grid[0][0], i: 0, j: 0}}
	heap.Init(h)
	res := 0
	for {
		cur := heap.Pop(h).(swimCell)
		d, i, j := cur.d, cur.i, cur.j
		// 途中水位的最大值即为答案
		if d > res {
			res = d
		}
		// 到达右下角终点
		if i == n-1 && j == n-1 {
			return res
		}
		// 把未访问且在范围内的邻居加入堆中
		for _, off := range [4][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
			x, y := i+off[0], j+off[1]
			if x >= 0 && x < n && y >= 0 && y < n && !visited[[2]int{x, y}] {
				visited[[2]int{x, y}] = true
				heap.Push(h, swimCell{d: grid[x][y], i: x, j: y})
			}
		}
	}
}
