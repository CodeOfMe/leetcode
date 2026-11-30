// 324. 摆动排序 II
package sol

import "container/heap"

// maxHeap324 在 []int 上实现大顶堆接口
type maxHeap324 []int

func (h maxHeap324) Len() int            { return len(h) }
func (h maxHeap324) Less(i, j int) bool  { return h[i] > h[j] }
func (h maxHeap324) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *maxHeap324) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *maxHeap324) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

// wiggleSort 用大顶堆：先入堆，再交替填充奇数索引和偶数索引
func wiggleSort(nums []int) {
	h := &maxHeap324{}
	heap.Init(h)
	for _, v := range nums {
		heap.Push(h, v)
	}
	// 交替填充奇数索引位置（1, 3, 5...），每次弹出最大值
	for i := 1; i < len(nums); i += 2 {
		nums[i] = heap.Pop(h).(int)
	}
	// 交替填充偶数索引位置（0, 2, 4...），每次弹出最大值
	for i := 0; i < len(nums); i += 2 {
		nums[i] = heap.Pop(h).(int)
	}
}
