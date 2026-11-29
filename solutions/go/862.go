// 862. Shortest Subarray with Sum at Least K
package sol

import "container/heap"

// 最小堆（按 preSum 再按 preIndex），忠实还原 Python 的堆解法
type shNode struct {
    ps int64
    pi int64
}
type shHeap []shNode

func (h shHeap) Len() int { return len(h) }
func (h shHeap) Less(i, j int) bool {
    if h[i].ps != h[j].ps {
        return h[i].ps < h[j].ps
    }
    return h[i].pi < h[j].pi
}
func (h shHeap) Swap(i, j int) { h[i], h[j] = h[j], h[i] }
func (h *shHeap) Push(x interface{}) { *h = append(*h, x.(shNode)) }
func (h *shHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// 返回元素和至少为 K 的最短子数组长度，不存在返回 -1
func shortestSubarray(A []int, K int) int {
    h := &shHeap{{0, -1}} // 初始 (0, -1) 处理边界
    heap.Init(h)
    const inf int64 = 1 << 60
    var l int64 = inf
    var sm int64 = 0

    for i, num := range A {
        sm += int64(num) // 累加前缀和
        dif := sm - int64(K)
        // 堆顶满足条件或长度不再更优时弹出并更新最小长度
        for h.Len() > 0 && ((*h)[0].ps <= dif || int64(i)-(*h)[0].pi >= l) {
            top := heap.Pop(h).(shNode)
            if int64(i)-top.pi < l {
                l = int64(i) - top.pi
            }
        }
        heap.Push(h, shNode{sm, int64(i)}) // 当前前缀和入堆
    }
    if l == inf {
        return -1
    }
    return int(l)
}
