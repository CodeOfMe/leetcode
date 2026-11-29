// 1019. Next Greater Node In Linked List
package sol

import "container/heap"

type ListNode struct {
    Val  int
    Next *ListNode
}

// item1019 表示堆元素 {value, index}，按 value 做小顶堆。
type item1019 struct {
    val, idx int
}
type minHeap1019 []item1019

func (h minHeap1019) Len() int            { return len(h) }
func (h minHeap1019) Less(i, j int) bool  { return h[i].val < h[j].val }
func (h minHeap1019) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *minHeap1019) Push(x interface{}) { *h = append(*h, x.(item1019)) }
func (h *minHeap1019) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// nextLargerNodes 用最小堆（按节点值）找每个节点的下一个更大值，对应 Python heapq 解法。
func nextLargerNodes(head *ListNode) []int {
    h := &minHeap1019{}
    heap.Init(h)
    var res []int
    j := 0
    for p := head; p != nil; p = p.Next {
        res = append(res, 0)
        for h.Len() > 0 && (*h)[0].val < p.Val {
            top := heap.Pop(h).(item1019)
            res[top.idx] = p.Val
        }
        heap.Push(h, item1019{p.Val, j})
        j++
    }
    return res
}
