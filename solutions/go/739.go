// 739. Daily Temperatures
package sol

import (
	"container/heap"
)

// 定义一个解决方案类，用于解决每日气温问题。
//
// 参数 T: 一维整数列表，表示每天的温度
// 返回值 res: 一维整数列表，表示等待升温天数
func dailyTemperatures(T []int) []int {
	res := make([]int, len(T)) // 初始化结果数组，长度与输入T相同，默认为0

	h := &tempHeap{}            // 初始化最小堆
	heap.Init(h)

	for j, t := range T { // 遍历温度列表
		for h.Len() > 0 && (*h)[0].temp < t { // 当堆顶元素小于当前温度时进行弹出操作
			it := heap.Pop(h).(tempItem) // 弹出堆顶元素，并获取其索引和值
			res[it.idx] = j - it.idx     // 计算等待天数并存储在结果数组中
		}

		heap.Push(h, tempItem{temp: t, idx: j}) // 将当前温度及索引压入堆中
	}

	return res // 返回最终的结果数组
}

type tempItem struct {
	temp int
	idx  int
}

type tempHeap []tempItem

func (h tempHeap) Len() int            { return len(h) }
func (h tempHeap) Less(i, j int) bool   { return h[i].temp < h[j].temp }
func (h tempHeap) Swap(i, j int)        { h[i], h[j] = h[j], h[i] }

func (h *tempHeap) Push(x interface{}) {
	*h = append(*h, x.(tempItem))
}

func (h *tempHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[0 : n-1]
	return x
}
