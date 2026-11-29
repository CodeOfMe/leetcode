// 313. Super Ugly Number
package sol

import (
    "container/heap"
)

// Faithful port of the heap-based solution: a min-heap stores candidate super ugly numbers,
// a map marks numbers already generated to avoid duplicates.
// Go ints are 64-bit on the judge, enough for the test values.
type intHeap []int64

func (h intHeap) Len() int            { return len(h) }
func (h intHeap) Less(i, j int) bool  { return h[i] < h[j] }
func (h intHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *intHeap) Push(x interface{}) { *h = append(*h, x.(int64)) }
func (h *intHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func nthSuperUglyNumber(n int, primes []int) int {
    // Initialize with the first super ugly number 1, the min-heap, and the used set
    h := &intHeap{}
    heap.Init(h)
    used := map[int64]bool{}
    var num int64 = 1 // arr = [1]

    // Compute from the second super ugly number up to the n-th
    for i := 1; i < n; i++ {
        for _, p := range primes {
            newNum := int64(p) * num // Generate new candidates and push them
            if !used[newNum] {
                heap.Push(h, newNum)
                used[newNum] = true
            }
        }
        num = heap.Pop(h).(int64) // Pop the minimum as the current super ugly number
    }

    return int(num) // The last element is the n-th super ugly number
}
