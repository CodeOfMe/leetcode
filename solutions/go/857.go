// 857. Minimum Cost to Hire K Workers
package sol

import (
	"container/heap"
	"sort"
)

// 按工资/质量比值排序，维护大小为 K 的最大质量堆
type worker857 struct {
	ratio float64
	q, w  int
}

// 最大质量堆（反转 Less 实现最大堆）
type maxHeap []int

func (h maxHeap) Len() int            { return len(h) }
func (h maxHeap) Less(i, j int) bool  { return h[i] > h[j] }
func (h maxHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *maxHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *maxHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

func mincostToHireWorkers(quality []int, wage []int, k int) float64 {
	n := len(quality)
	workers := make([]worker857, n)
	for i := 0; i < n; i++ {
		workers[i] = worker857{float64(wage[i]) / float64(quality[i]), quality[i], wage[i]}
	}
	sort.Slice(workers, func(i, j int) bool { return workers[i].ratio < workers[j].ratio })

	h := &maxHeap{}
	heap.Init(h)
	sumq := 0.0
	result := 1e18 // 对应 float("inf")
	for _, wk := range workers {
		ratio, q := wk.ratio, wk.q
		heap.Push(h, q)
		sumq += float64(q)
		if h.Len() > k { // 弹出质量最大的工人
			sumq -= float64(heap.Pop(h).(int))
		}
		if h.Len() == k { // 恰好 K 人时更新最小成本
			if ratio*sumq < result {
				result = ratio * sumq
			}
		}
	}
	return result
}
