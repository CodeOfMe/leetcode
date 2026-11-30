// 332. Reconstruct Itinerary
package sol

import "sort"

// 用排序数组模拟最小堆，忠实还原 Python heapsort 贪心思路
func findItinerary(tickets [][]string) []string {
	graph := map[string][]string{}
	for _, t := range tickets {
		graph[t[0]] = append(graph[t[0]], t[1])
	}
	for k := range graph {
		sort.Strings(graph[k])
	}

	stack := []string{"JFK"}
	reached := []string{}
	for len(stack) > 0 {
		cur := stack[len(stack)-1]
		list := graph[cur]
		if len(list) > 0 {
			stack = append(stack, list[0])
			graph[cur] = list[1:] // 弹出最小目的地
		} else {
			reached = append(reached, cur)
			stack = stack[:len(stack)-1]
		}
	}
	// 反转路径
	for i, j := 0, len(reached)-1; i < j; i, j = i+1, j-1 {
		reached[i], reached[j] = reached[j], reached[i]
	}
	return reached
}
