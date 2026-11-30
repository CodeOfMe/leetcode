// 264. Ugly Number II
package sol

import (
    "container/heap"
)

// intHeap 实现最小堆，忠实还原 Python 的堆解法
type intHeap []int

func (h intHeap) Len() int            { return len(h) }
func (h intHeap) Less(i, j int) bool  { return h[i] < h[j] }
func (h intHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *intHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *intHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// 用最小堆 + 去重集合逐个生成丑数，返回第 n 个
func nthUglyNumber(n int) int {
    h := &intHeap{1}
    heap.Init(h)
    used := map[int]bool{1: true}
    arr := []int{}
    for i := 0; i < n; i++ {
        num := heap.Pop(h).(int)
        arr = append(arr, num)
        for _, p := range []int{2, 3, 5} {
            if !used[p*num] {
                heap.Push(h, p*num)
                used[p*num] = true
            }
        }
    }
    return arr[len(arr)-1]
}
