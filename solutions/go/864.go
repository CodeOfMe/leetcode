// 864. Shortest Path to Get All Keys
package sol

import "container/heap"

// 优先队列元素 (moves, x, y, state)，按 moves 构成小顶堆
type bfsNode struct {
    moves, x, y, state int
}
type bfsHeap []bfsNode

func (h bfsHeap) Len() int            { return len(h) }
func (h bfsHeap) Less(i, j int) bool  { return h[i].moves < h[j].moves }
func (h bfsHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *bfsHeap) Push(x interface{}) { *h = append(*h, x.(bfsNode)) }
func (h *bfsHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// 状态压缩 BFS，找收集所有钥匙的最短路径，不可达返回 -1
func shortestPathAllKeys(grid []string) int {
    m, n := len(grid), len(grid[0])
    finalMask, si, sj := 0, 0, 0
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            ch := grid[i][j]
            if ch >= 'a' && ch <= 'f' {
                finalMask |= 1 << (ch - 'a')
            } else if ch == '@' {
                si, sj = i, j
            }
        }
    }
    h := &bfsHeap{{0, si, sj, 0}}
    heap.Init(h)
    memo := map[[3]int]bool{}
    dx := [4]int{-1, 1, 0, 0}
    dy := [4]int{0, 0, -1, 1}

    for h.Len() > 0 {
        cur := heap.Pop(h).(bfsNode)
        if cur.state == finalMask {
            return cur.moves
        }
        for d := 0; d < 4; d++ {
            x, y := cur.x+dx[d], cur.y+dy[d]
            if x < 0 || x >= m || y < 0 || y >= n {
                continue
            }
            ch := grid[x][y]
            if ch == '#' {
                continue
            }
            // 遇到锁门但没拿到对应钥匙则跳过
            if ch >= 'A' && ch <= 'F' && cur.state&(1<<(ch-'A')) == 0 {
                continue
            }
            newState := cur.state
            if ch >= 'a' && ch <= 'f' {
                newState |= 1 << (ch - 'a')
            }
            key := [3]int{newState, x, y}
            if !memo[key] {
                memo[key] = true
                heap.Push(h, bfsNode{cur.moves + 1, x, y, newState})
            }
        }
    }
    return -1
}
