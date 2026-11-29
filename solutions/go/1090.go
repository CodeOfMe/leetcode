// 1090. Largest Values From Labels
package sol

import "container/heap"

// 最大堆（按 value），忠实还原 Python 的堆解法
type item1090 struct {
	val int
	lab int
}
type maxHeap1090 []item1090

func (h maxHeap1090) Len() int            { return len(h) }
func (h maxHeap1090) Less(i, j int) bool  { return h[i].val > h[j].val } // 最大堆
func (h maxHeap1090) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *maxHeap1090) Push(x interface{}) { *h = append(*h, x.(item1090)) }
func (h *maxHeap1090) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

func largestValsFromLabels(values []int, labels []int, num_wanted int, use_limit int) int {
	cnt := map[int]int{} // 记录每个标签的使用次数

	// 构建最大堆（按 value）
	h := &maxHeap1090{}
	heap.Init(h)
	for i := range values {
		heap.Push(h, item1090{values[i], labels[i]})
	}

	use, sm := 0, 0 // 使用次数和总和
	// 当剩余想要的数量大于零且堆中还有元素时
	for use < num_wanted && h.Len() > 0 {
		e := heap.Pop(h).(item1090) // 弹出当前最大的值及其标签
		b := e.lab
		if cnt[b] < use_limit { // 检查该标签是否已达到限制
			sm += e.val // 更新总和
			use++       // 增加使用次数
			cnt[b]++    // 标记此标签已被使用一次
		}
	}
	return sm
}
