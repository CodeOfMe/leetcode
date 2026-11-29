// 871. Minimum Number of Refueling Stops
package sol

import "container/heap"

// 状态元素 (refill, negFuel, pos, index)，按 refill 作小顶堆
type refNode struct {
    refill  int
    negFuel int64
    pos     int
    index   int
}
type refHeap []refNode

func (h refHeap) Len() int { return len(h) }
func (h refHeap) Less(i, j int) bool {
    if h[i].refill != h[j].refill {
        return h[i].refill < h[j].refill
    }
    if h[i].negFuel != h[j].negFuel {
        return h[i].negFuel < h[j].negFuel
    }
    if h[i].pos != h[j].pos {
        return h[i].pos < h[j].pos
    }
    return h[i].index < h[j].index
}
func (h refHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *refHeap) Push(x interface{}) { *h = append(*h, x.(refNode)) }
func (h *refHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// 返回到达 target 所需的最少加油次数，不可达返回 -1
func minRefuelStops(target int, startFuel int, stations [][]int) int {
    h := &refHeap{{0, -int64(startFuel), 0, 0}}
    heap.Init(h)
    memo := map[[2]int]bool{}
    n := len(stations)

    for h.Len() > 0 {
        cur := heap.Pop(h).(refNode)
        fuel := -cur.negFuel
        if cur.index == n && fuel-int64(target-cur.pos) >= 0 {
            return cur.refill
        } else {
            sPos := stations[cur.index][0]
            add := stations[cur.index][1]
            key := [2]int{cur.index, cur.refill}
            if !memo[key] && fuel-int64(sPos-cur.pos) >= 0 {
                memo[key] = true
                // 加油
                heap.Push(h, refNode{cur.refill + 1, -(fuel - int64(sPos-cur.pos) + int64(add)), sPos, cur.index + 1})
                // 不加油
                heap.Push(h, refNode{cur.refill, -(fuel - int64(sPos-cur.pos)), sPos, cur.index + 1})
            }
        }
    }
    return -1
}
