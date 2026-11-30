// 132. Palindrome Partitioning II
package sol

import "container/heap"

// 小根堆，元素为打包后的 int64 key
type minCutHeap []int64

func (h minCutHeap) Len() int            { return len(h) }
func (h minCutHeap) Less(i, j int) bool  { return h[i] < h[j] }
func (h minCutHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *minCutHeap) Push(x interface{}) { *h = append(*h, x.(int64)) }
func (h *minCutHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func minCut(s string) int {
    n := len(s)
    if n == 0 {
        return 0
    }
    base := n + 1

    // pal[i] 记录从 i 出发所有回文子串的结束位置 j+1
    pal := make([][]int, n)
    isPal := func(i, j int) bool {
        for i < j {
            if s[i] != s[j] {
                return false
            }
            i++
            j--
        }
        return true
    }
    for i := 0; i < n; i++ {
        for j := i; j < n; j++ {
            if isPal(i, j) {
                pal[i] = append(pal[i], j+1)
            }
        }
    }

    // 优先队列 BFS：状态按 (cuts, -pos) 升序，打包为 cuts*base + (n-pos)
    h := &minCutHeap{}
    heap.Init(h)
    start := int64(0*base + (n - 0))
    heap.Push(h, start)
    used := map[int64]bool{start: true}

    for h.Len() > 0 {
        key := heap.Pop(h).(int64)
        cuts := int(key / int64(base))
        pos := n - int(key%int64(base))

        // 到达末尾：返回切割次数减一（最后一刀不需要）
        if pos == n {
            return cuts - 1
        }

        for _, j := range pal[pos] {
            nk := int64((cuts+1)*base + (n - j))
            if !used[nk] {
                used[nk] = true
                heap.Push(h, nk)
            }
        }
    }
    return 0
}
