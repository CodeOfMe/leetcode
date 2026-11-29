// 743. Network Delay Time
package sol

import "container/heap"

// 小顶堆元素 (time, node)，还原 Python 的 heapq Dijkstra
type hItem struct{ time, node int }
type hHeap []hItem

func (h hHeap) Len() int            { return len(h) }
func (h hHeap) Less(i, j int) bool  { return h[i].time < h[j].time }
func (h hHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *hHeap) Push(x interface{}) { *h = append(*h, x.(hItem)) }
func (h *hHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func networkDelayTime(times [][]int, N int, K int) int {
    // 构建邻接表
    adj := map[int][][2]int{}
    for _, e := range times {
        adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
    }

    // 优先队列进行 Dijkstra
    h := &hHeap{{0, K}}
    heap.Init(h)
    t := map[int]int{} // 已确定最短时间的节点

    for h.Len() > 0 {
        it := heap.Pop(h).(hItem)
        if _, ok := t[it.node]; ok {
            continue
        }
        t[it.node] = it.time // 记录当前节点最短时间
        for _, vw := range adj[it.node] {
            heap.Push(h, hItem{it.time + vw[1], vw[0]}) // 更新邻接节点入队
        }
    }

    // 所有节点都可达时返回最长时间，否则 -1
    if len(t) != N {
        return -1
    }
    ans := 0
    for _, v := range t {
        if v > ans {
            ans = v
        }
    }
    return ans
}
