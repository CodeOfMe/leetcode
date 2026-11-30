// 407. Trapping Rain Water II
package sol

import "container/heap"

// 优先队列（小根堆）元素：高度与坐标
type cell struct {
    h, i, j int
}

type minHeap []cell

func (h minHeap) Len() int            { return len(h) }
func (h minHeap) Less(a, b int) bool   { return h[a].h < h[b].h }
func (h minHeap) Swap(a, b int)        { h[a], h[b] = h[b], h[a] }
func (h *minHeap) Push(x interface{})  { *h = append(*h, x.(cell)) }
func (h *minHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// 计算给定高度地图中的雨水量
func trapRainWater(heightMap [][]int) int {
    m := len(heightMap)
    n := 0
    if m > 0 {
        n = len(heightMap[0])
    }
    if m < 3 || n < 3 {
        return 0
    }

    h := &minHeap{}
    heap.Init(h)
    trapped := 0

    // 将外圈的格子加入堆中，并标记为已访问（-1）
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if i == 0 || i == m-1 || j == 0 || j == n-1 {
                heap.Push(h, cell{heightMap[i][j], i, j})
                heightMap[i][j] = -1
            }
        }
    }

    dx := [4]int{1, -1, 0, 0}
    dy := [4]int{0, 0, 1, -1}

    // 处理堆中的每一个格子
    for h.Len() > 0 {
        cur := heap.Pop(h).(cell)
        for d := 0; d < 4; d++ {
            x, y := cur.i+dx[d], cur.j+dy[d]
            // 检查是否为内部格子且未访问
            if x > 0 && x < m-1 && y > 0 && y < n-1 && heightMap[x][y] != -1 {
                // 计算并累加能存储的水量
                trapped += max(cur.h-heightMap[x][y], 0)
                // 将当前格子加入堆中（边界取较大者）
                heap.Push(h, cell{max(heightMap[x][y], cur.h), x, y})
                heightMap[x][y] = -1 // 标记为已访问
            }
        }
    }
    return trapped
}

func max(a, b int) int {
    if a > b {
        return a
    }
    return b
}
