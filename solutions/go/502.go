// 502. IPO
package sol

import "container/heap"

// 仿 Python：new 为按资本最小堆，pool 为按利润最大堆（存负数）。
// 每次把 capital<=W 的项目移入 pool，再取最大利润累加到 W。

type Proj struct{ c, p int }
type ProjHeap []Proj

func (h ProjHeap) Len() int           { return len(h) }
func (h ProjHeap) Less(i, j int) bool { return h[i].c < h[j].c }
func (h ProjHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *ProjHeap) Push(x interface{}) { *h = append(*h, x.(Proj)) }
func (h *ProjHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

type IntHeap []int

func (h IntHeap) Len() int           { return len(h) }
func (h IntHeap) Less(i, j int) bool { return h[i] > h[j] } // 最大堆
func (h IntHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *IntHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *IntHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func findMaximizedCapital(k int, W int, Profits []int, Capital []int) int {
    newh := &ProjHeap{}
    for i := range Capital {
        *newh = append(*newh, Proj{Capital[i], Profits[i]})
    }
    heap.Init(newh)
    pool := &IntHeap{}
    heap.Init(pool)
    for i := 0; i < k; i++ {
        for newh.Len() > 0 && (*newh)[0].c <= W {
            pr := heap.Pop(newh).(Proj)
            heap.Push(pool, pr.p)
        }
        if pool.Len() == 0 {
            break
        }
        W += heap.Pop(pool).(int)
    }
    return W
}
