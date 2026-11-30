// 239. Sliding Window Maximum
package sol

import "container/heap"

// intHeap 实现最大堆
type intHeap []int

func (h intHeap) Len() int            { return len(h) }
func (h intHeap) Less(i, j int) bool  { return h[i] > h[j] } // 大顶堆
func (h intHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *intHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *intHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func maxSlidingWindow(nums []int, k int) []int {
    cnt := map[int]int{} // 统计元素出现次数
    h := &intHeap{}      // 最大堆，维护当前窗口的最大值
    heap.Init(h)
    res := []int{}

    for i, num := range nums {
        heap.Push(h, num) // 当前数入堆，并更新计数
        cnt[num]++

        // 懒删除：堆顶若已不在窗口内（计数为 0）则弹出
        for cnt[(*h)[0]] == 0 {
            heap.Pop(h)
        }

        if i >= k-1 {
            res = append(res, (*h)[0]) // 堆顶即窗口最大值
            cnt[nums[i-k+1]]--         // 移出窗口最左元素
        }
    }
    return res
}
