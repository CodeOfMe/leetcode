// 787. Cheapest Flights Within K Stops
package sol

import "container/heap"

// 优先队列元素：价格、城市、剩余中转次数
type flightItem struct {
	price, city, stop int
}

type flightHeap []flightItem

func (h flightHeap) Len() int            { return len(h) }
func (h flightHeap) Less(i, j int) bool  { return h[i].price < h[j].price }
func (h flightHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *flightHeap) Push(x interface{}) { *h = append(*h, x.(flightItem)) }
func (h *flightHeap) Pop() interface{} {
	old := *h
	n := len(old)
	x := old[n-1]
	*h = old[:n-1]
	return x
}

// Dijkstra 风格优先队列搜索，返回不超过 K 次中转的最便宜票价，否则 -1
func findCheapestPrice(n int, flights [][]int, src int, dst int, K int) int {
	flight := map[int][][2]int{} // 出发地 -> [(目的地, 价格)]
	for _, f := range flights {
		flight[f[0]] = append(flight[f[0]], [2]int{f[1], f[2]})
	}

	h := &flightHeap{}
	heap.Init(h)
	heap.Push(h, flightItem{0, src, K + 1}) // 起点价格 0，K+1 次中转机会

	for h.Len() > 0 {
		cur := heap.Pop(h).(flightItem)
		if cur.city == dst {
			return cur.price // 到达目的地即返回
		} else if cur.stop > 0 {
			for _, cp := range flight[cur.city] {
				heap.Push(h, flightItem{cur.price + cp[1], cp[0], cur.stop - 1})
			}
		}
	}
	return -1
}
