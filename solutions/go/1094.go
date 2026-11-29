// 1094. Car Pooling
package sol

import "sort"

// 事件 (time, passenger_change)。Python 用最小堆按 (time, change) 弹出；
// 这里把所有事件按 (time, change) 升序排序，等价于堆的弹出顺序。
type ev1094 struct {
	time   int
	change int
}

// 若全程载客量都不超过 capacity 返回 true，否则 false
func carPooling(trips [][]int, capacity int) bool {
	events := []ev1094{}
	// 遍历每个行程，按上下车时间加入事件
	for _, t := range trips {
		a, b, c := t[0], t[1], t[2]
		events = append(events, ev1094{b, a})  // 上车站点
		events = append(events, ev1094{c, -a}) // 下车站点（负数表示下车乘客）
	}
	sort.Slice(events, func(i, j int) bool {
		if events[i].time != events[j].time {
			return events[i].time < events[j].time
		}
		return events[i].change < events[j].change
	})

	cur := 0 // 当前载客量
	// 遍历事件，处理每个事件
	for _, e := range events {
		cur += e.change
		if cur > capacity {
			return false // 超过容量限制
		}
	}
	return true // 全程未超出载客量
}
