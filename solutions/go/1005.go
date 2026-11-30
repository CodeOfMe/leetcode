// 1005. Largest Sum of Array After K Negations
package sol

import "container/heap"

// 最小堆，忠实还原 Python 的 heapq 解法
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

func largestSumAfterKNegations(A []int, K int) int {
	// 将列表转换为最小堆，以便高效地获取最负元素
	h := intHeap(A)
	heap.Init(&h)

	for i := 0; i < K; i++ {
		val := heap.Pop(&h).(int) // 弹出并处理最负的元素
		heap.Push(&h, -val)      // 推入其相反数
	}

	sum := 0
	for _, v := range h {
		sum += v // 返回堆中所有元素之和
	}
	return sum
}
