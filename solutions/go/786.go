// 786. Kth Smallest Prime Fraction
package sol

import "container/heap"

// 堆元素：分数值与 (分子下标 l, 分母下标 r)
type fracNode struct {
	val    float64
	l, r   int
}

type fracHeap []fracNode

func (h fracHeap) Len() int            { return len(h) }
func (h fracHeap) Less(i, j int) bool  { return h[i].val < h[j].val }
func (h fracHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *fracHeap) Push(x interface{}) { *h = append(*h, x.(fracNode)) }
func (h *fracHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

// 用最小堆枚举分数，返回第 K 小的质分数 [分子, 分母]
func kthSmallestPrimeFraction(A []int, K int) []int {
	n := len(A)
	h := &fracHeap{}
	heap.Init(h)
	used := map[[2]int]bool{}

	heap.Push(h, fracNode{float64(A[0]) / float64(A[n-1]), 0, n - 1})
	used[[2]int{0, n - 1}] = true

	l, r := 0, n-1
	for i := 0; i < K; i++ {
		if h.Len() == 0 {
			break // 堆空则结束
		}
		cur := heap.Pop(h).(fracNode)
		l, r = cur.l, cur.r

		// 左侧下一个分数组合 (l+1, r)
		if l+1 < r && !used[[2]int{l + 1, r}] {
			heap.Push(h, fracNode{float64(A[l+1]) / float64(A[r]), l + 1, r})
			used[[2]int{l + 1, r}] = true
		}
		// 右侧上一个分数组合 (l, r-1)
		if l < r-1 && !used[[2]int{l, r - 1}] {
			heap.Push(h, fracNode{float64(A[l]) / float64(A[r-1]), l, r - 1})
			used[[2]int{l, r - 1}] = true
		}
	}
	return []int{A[l], A[r]}
}
