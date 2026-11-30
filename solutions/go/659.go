// 659. Split Array into Consecutive Subsequences
package sol

import "container/heap"

// 忠实移植 Python 堆解法：小顶堆存 (n, l)，last 记录每个数字剩余次数。
type heapItem struct{ n, l int }

type itemHeap []heapItem

func (h itemHeap) Len() int { return len(h) }
func (h itemHeap) Less(i, j int) bool {
	if h[i].n != h[j].n {
		return h[i].n < h[j].n
	}
	return h[i].l < h[j].l
}
func (h itemHeap) Swap(i, j int) { h[i], h[j] = h[j], h[i] }
func (h *itemHeap) Push(x any) { *h = append(*h, x.(heapItem)) }
func (h *itemHeap) Pop() any {
	old := *h
	n := len(old)
	it := old[n-1]
	*h = old[:n-1]
	return it
}

func isPossible(nums []int) bool {
	h := &itemHeap{}
	heap.Init(h)
	last := map[int]int{}
	for _, num := range nums {
		last[num]++
		if h.Len() > 0 && (*h)[0].n <= num-1 {
			if (*h)[0].n < num-1 {
				return false
			}
			last[num-1]--
			top := heap.Pop(h).(heapItem)
			if top.l == -1 {
				heap.Push(h, heapItem{num, -2})
			} else {
				heap.Push(h, heapItem{top.n + 1, top.l - 1})
			}
		} else if last[num-1] == 0 {
			heap.Push(h, heapItem{num, -1})
		} else {
			last[num-1]--
		}
	}
	return h.Len() == 0
}
