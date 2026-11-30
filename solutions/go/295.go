// 295. Find Median from Data Stream
package sol

import "container/heap"

// IntMinHeap is a min-heap of ints.
type IntMinHeap []int

func (h IntMinHeap) Len() int            { return len(h) }
func (h IntMinHeap) Less(i, j int) bool  { return h[i] < h[j] }
func (h IntMinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *IntMinHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *IntMinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

// IntMaxHeap is a max-heap of ints (inverted Less).
type IntMaxHeap []int

func (h IntMaxHeap) Len() int           { return len(h) }
func (h IntMaxHeap) Less(i, j int) bool { return h[i] > h[j] }
func (h IntMaxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *IntMaxHeap) Push(x interface{}) { *h = append(*h, x.(int)) }
func (h *IntMaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func pushMin(h *IntMinHeap, x int) { heap.Push(h, x) }
func popMin(h *IntMinHeap) int     { return heap.Pop(h).(int) }
func topMin(h *IntMinHeap) int     { return (*h)[0] }
func pushMax(h *IntMaxHeap, x int) { heap.Push(h, x) }
func popMax(h *IntMaxHeap) int     { return heap.Pop(h).(int) }
func topMax(h *IntMaxHeap) int     { return (*h)[0] }

// MedianFinder finds the median of a data stream, keeping a median buffer of 1-2 values.
type MedianFinder struct {
    m []int        // median buffer (1 or 2 values)
    l IntMaxHeap   // max-heap (Python's self.l stored negated values)
    r IntMinHeap   // min-heap
}

func Constructor295() *MedianFinder {
    return &MedianFinder{}
}

func (f *MedianFinder) AddNum(num int) {
    // If the median buffer is empty, just add the first number
    if len(f.m) == 0 {
        f.m = []int{num}
    } else if len(f.m) == 1 { // If the median buffer has one element
        mid := f.m[0]
        if num >= mid {
            // New number >= current median: push through the right min-heap
            pushMin(&f.r, num)
            f.m = []int{mid, topMin(&f.r)}
            popMin(&f.r)
        } else {
            // New number < current median: adjust the heap and update the median
            pushMax(&f.l, num)
            f.m = []int{topMax(&f.l), mid}
            popMax(&f.l)
        }
    } else { // If the median buffer has two elements
        m1, m2 := f.m[0], f.m[1]
        if num >= m2 {
            // New number >= the second median
            pushMin(&f.r, num)
            pushMax(&f.l, m1)
            f.m = []int{m2}
        } else if num <= m1 {
            // New number < the first median
            pushMax(&f.l, num)
            pushMin(&f.r, m2)
            f.m = []int{m1}
        } else {
            // New number lies between the two medians: adjust both heaps and update the median
            pushMax(&f.l, m1)
            pushMin(&f.r, m2)
            f.m = []int{num}
        }
    }
}

func (f *MedianFinder) FindMedian() float64 {
    // Compute the average of the current median buffer as the median
    s := 0
    for _, x := range f.m {
        s += x
    }
    return float64(s) / float64(len(f.m))
}
