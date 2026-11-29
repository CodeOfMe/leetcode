// 1109. Corporate Flight Bookings
package sol

import "sort"

// corpFlightBookings 扫描线：把每个预订拆成起点 +k 与终点后 -k 两个事件，
// 按位置排序后累加得到每个航班的预订人数。
func corpFlightBookings(bookings [][]int, n int) []int {
    res := make([]int, n)

    // 事件 [pos, delta]：区间 [first, second] 上贡献 +seats，即 first-1 处 +seats、second 处 -seats
    events := make([][2]int, 0, 2*len(bookings))
    for _, b := range bookings {
        events = append(events, [2]int{b[0] - 1, b[2]})
        events = append(events, [2]int{b[1], -b[2]})
    }
    // 对应 Python 的 sorted：先按位置，再按 delta（负值在前）
    sort.Slice(events, func(i, j int) bool {
        if events[i][0] != events[j][0] {
            return events[i][0] < events[j][0]
        }
        return events[i][1] < events[j][1]
    })

    i, cur := 0, 0
    for _, e := range events {
        j, val := e[0], e[1]
        // 把 [i, j) 区间的结果填上当前累计值
        for i < j {
            res[i] = cur
            i++
        }
        cur += val
    }
    return res
}
