// 373. Find K Pairs with Smallest Sums
package sol

import "container/heap"

// 最小堆存 (sum, i, j)。先把 nums1[i] 配 nums2[0] 入堆，
// 每次弹最小再推 (i, j+1)，取满 k 对。
type pairHeap [][3]int

func (h pairHeap) Len() int            { return len(h) }
func (h pairHeap) Less(i, j int) bool  { return h[i][0] < h[j][0] }
func (h pairHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *pairHeap) Push(x interface{}) { *h = append(*h, x.([3]int)) }
func (h *pairHeap) Pop() interface{} {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func kSmallestPairs(nums1 []int, nums2 []int, k int) [][]int {
    res := [][]int{}
    if len(nums1) == 0 || len(nums2) == 0 || k <= 0 {
        return res
    }
    n := len(nums2)
    h := &pairHeap{}
    heap.Init(h)
    for i := range nums1 {
        heap.Push(h, [3]int{nums1[i] + nums2[0], i, 0})
    }
    for cnt := 0; h.Len() > 0 && cnt < k; cnt++ {
        top := heap.Pop(h).([3]int)
        i, j := top[1], top[2]
        res = append(res, []int{nums1[i], nums2[j]})
        if j+1 < n {
            heap.Push(h, [3]int{nums1[i] + nums2[j+1], i, j + 1})
        }
    }
    return res
}
