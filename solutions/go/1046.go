// 1046. Last Stone Weight
package sol

import "container/heap"

// 最大堆实现
type maxHeap []int

func (h maxHeap) Len() int            { return len(h) }
func (h maxHeap) Less(i, j int) bool   { return h[i] > h[j] }
func (h maxHeap) Swap(i, j int)        { h[i], h[j] = h[j], h[i] }
func (h *maxHeap) Push(x interface{})  { *h = append(*h, x.(int)) }
func (h *maxHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

// lastStoneWeight 最大堆模拟取两最重石块相减
func lastStoneWeight(stones []int) int {
	h := &maxHeap{}
	for _, s := range stones {
		*h = append(*h, s)
	}
	heap.Init(h)
	for h.Len() > 1 {
		a := heap.Pop(h).(int)
		b := heap.Pop(h).(int)
		heap.Push(h, a-b)
	}
	if h.Len() == 0 {
		return 0
	}
	return (*h)[0]
}
