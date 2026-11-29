// 703. Kth Largest Element in a Stream
package sol

import "container/heap"

// 小顶堆，维护前 k 大的元素，堆顶即第 k 大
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

type KthLargest struct {
	pool *intHeap
	k    int
}

func Constructor703(k int, nums []int) KthLargest {
	h := &intHeap{}
	heap.Init(h)
	for _, v := range nums {
		heap.Push(h, v)
	}
	for h.Len() > k {
		heap.Pop(h)
	}
	return KthLargest{pool: h, k: k}
}

func (this *KthLargest) Add(val int) int {
	if this.pool.Len() < this.k {
		heap.Push(this.pool, val)
	} else if this.pool.Len() > 0 && val > (*this.pool)[0] {
		(*this.pool)[0] = val
		heap.Fix(this.pool, 0)
	}
	return (*this.pool)[0]
}
