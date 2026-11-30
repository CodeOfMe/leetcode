// 945. Minimum Increment to Make Array Unique
package sol

import (
    "container/heap"
)

type heap945 []int

func (h heap945) Len() int            { return len(h) }
func (h heap945) Less(i, j int) bool  { return h[i] < h[j] }
func (h heap945) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *heap945) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *heap945) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// 算法思路：用最小堆按升序处理每个数；used 记录已占用的数；
// empty 是 [0,80000) 中未被原始数组占用的数（降序存放，末尾即最小可用空位）。
// 弹出 num 时若未占用则标记；否则从 empty 末尾找一个 >= num 的空位填补，累加移动次数。
func minIncrementForUnique(A []int) int {
    if len(A) == 0 {
        return 0
    }
    const MAXV = 80000
    st := map[int]bool{}
    for _, v := range A {
        st[v] = true
    }
    used := map[int]bool{}
    h := heap945{}
    for _, v := range A {
        h = append(h, v)
    }
    heap.Init(&h)
    // empty：未被原始数组占用的数，降序存放，末尾为最小可用空位
    empty := []int{}
    for i := 0; i < MAXV; i++ {
        if !st[i] {
            empty = append(empty, i)
        }
    }
    for i, j := 0, len(empty)-1; i < j; i, j = i+1, j-1 {
        empty[i], empty[j] = empty[j], empty[i]
    }
    move := 0
    for h.Len() > 0 {
        num := heap.Pop(&h).(int)
        if !used[num] {
            used[num] = true
        } else {
            for len(empty) > 0 && empty[len(empty)-1] < num {
                empty = empty[:len(empty)-1]
            }
            move += empty[len(empty)-1] - num
            heap.Push(&h, empty[len(empty)-1])
            empty = empty[:len(empty)-1]
        }
    }
    return move
}
