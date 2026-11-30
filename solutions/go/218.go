// 218. The Skyline Problem
package sol

import (
    "container/heap"
    "sort"
)

// 小顶堆元素 (negH, R)，对应 Python 的优先队列元组
type spHeap struct{ h, r []int }

func (h spHeap) Len() int            { return len(h.h) }
func (h spHeap) Less(i, j int) bool  { return h.h[i] < h.h[j] }
func (h spHeap) Swap(i, j int)       { h.h[i], h.h[j] = h.h[j], h.h[i]; h.r[i], h.r[j] = h.r[j], h.r[i] }
func (h *spHeap) Push(x interface{}) { p := x.([2]int); h.h = append(h.h, p[0]); h.r = append(h.r, p[1]) }
func (h *spHeap) Pop() interface{} {
    n := len(h.h) - 1
    v := [2]int{h.h[n], h.r[n]}
    h.h = h.h[:n]
    h.r = h.r[:n]
    return v
}

type spEvent struct{ x, negH, r int }

// 事件法：开始事件 (L,-H,R)，结束事件 (R,0,0)，排序后扫描。
func getSkyline(buildings [][]int) [][]int {
    events := []spEvent{}
    for _, b := range buildings {
        events = append(events, spEvent{b[0], -b[2], b[1]})
    }
    for _, b := range buildings {
        events = append(events, spEvent{b[1], 0, 0})
    }
    // Python tuple 排序：先 x 再 negH（0=结束事件排在同 x 的开始事件之后）
    sort.SliceStable(events, func(i, j int) bool {
        if events[i].x != events[j].x {
            return events[i].x < events[j].x
        }
        return events[i].negH < events[j].negH
    })

    hp := &spHeap{h: []int{0}, r: []int{mathMaxInt}}
    heap.Init(hp)
    res := [][]int{}
    lastH := 0 // res[-1][1] 初值
    for _, e := range events {
        for e.x >= hp.r[0] {
            heap.Pop(hp)
        }
        if e.negH != 0 {
            heap.Push(hp, [2]int{e.negH, e.r})
        }
        if lastH+hp.h[0] != 0 {
            res = append(res, []int{e.x, -hp.h[0]})
            lastH = -hp.h[0]
        }
    }
    return res
}

const mathMaxInt = int(^uint(0) >> 1)
