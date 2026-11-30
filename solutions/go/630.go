// 630. Course Schedule III
package sol

import (
    "container/heap"
    "sort"
)

// 最多能完成的课程数：按结束时间排序，贪心 + 大顶堆。
// 每次加入当前课程时长；若总时长超过该课程结束时间，则移除时长最大的一门。

// intHeap 实现大顶堆（Less 取反）。
type intHeap []int

func (h intHeap) Len() int           { return len(h) }
func (h intHeap) Less(i, j int) bool { return h[i] > h[j] }
func (h intHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *intHeap) Push(x any)        { *h = append(*h, x.(int)) }
func (h *intHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func scheduleCourse(courses [][]int) int {
    // 按结束时间排序
    sort.Slice(courses, func(i, j int) bool {
        return courses[i][1] < courses[j][1]
    })

    pq := &intHeap{}
    heap.Init(pq)
    start := 0 // 当前已完成课程的时间总和

    for _, c := range courses {
        t, end := c[0], c[1]
        start += t // 加入当前课程所需时间
        heap.Push(pq, t)

        for start > end { // 总时长超过结束时间
            start -= heap.Pop(pq).(int) // 移除时长最大的课程
        }
    }
    return pq.Len()
}
