// 1172. Dinner Plate Stacks
package sol

import "container/heap"

// 仿 Python：l 为可 push 栈索引的最小堆，r 为可 pop 最大索引（存负数模拟最小堆）。
type IntHeap []int

func (h IntHeap) Len() int            { return len(h) }
func (h IntHeap) Less(i, j int) bool  { return h[i] < h[j] }
func (h IntHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *IntHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *IntHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

type DinnerPlates struct {
    c      int
    stacks [][]int
    l      *IntHeap
    r      *IntHeap
}

func Constructor(capacity int) DinnerPlates {
    l := &IntHeap{}
    r := &IntHeap{}
    heap.Init(l)
    heap.Init(r)
    return DinnerPlates{c: capacity, stacks: [][]int{}, l: l, r: r}
}

func (dp *DinnerPlates) Push(val int) {
    if dp.l.Len() == 0 {
        for dp.r.Len() > 0 && len(dp.stacks[-(*dp.r)[0]]) == 0 {
            heap.Pop(dp.r)
        }
        i := 0
        if dp.r.Len() > 0 {
            i = -(*dp.r)[0] + 1
        }
        dp.stacks = append(dp.stacks, []int{val})
        heap.Push(dp.r, -i)
        if len(dp.stacks[i]) < dp.c {
            heap.Push(dp.l, i)
        }
    } else {
        i := (*dp.l)[0]
        if len(dp.stacks[i]) == 0 {
            heap.Push(dp.r, -i)
        }
        dp.stacks[i] = append(dp.stacks[i], val)
        if len(dp.stacks[i]) == dp.c {
            heap.Pop(dp.l)
        }
    }
}

func (dp *DinnerPlates) PopAtStack(index int) int {
    if index < len(dp.stacks) && len(dp.stacks[index]) > 0 {
        s := dp.stacks[index]
        ret := s[len(s)-1]
        dp.stacks[index] = s[:len(s)-1]
        if len(dp.stacks[index]) == dp.c-1 {
            heap.Push(dp.l, index)
        }
        return ret
    }
    return -1
}

func (dp *DinnerPlates) Pop() int {
    for dp.r.Len() > 0 && len(dp.stacks[-(*dp.r)[0]]) == 0 {
        heap.Pop(dp.r)
    }
    if dp.r.Len() == 0 {
        return -1
    }
    return dp.PopAtStack(-(*dp.r)[0])
}
