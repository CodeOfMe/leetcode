// 517. Super Washing Machines
package sol

// 求使所有机器水量相等的最小移动次数。
// target 为目标均值；若总量不能被机器数整除则无解返回 -1。
// 对每台机器 i：l 为左侧需要移出的水量，r 为右侧需要移出的水量，
// 答案取 max(res, l+r, l, r)。
func findMinMoves(machines []int) int {
    n := len(machines)
    var total int64 = 0
    for _, m := range machines {
        total += int64(m)
    }
    target := total / int64(n) // 机器水量非负，整除与 Python // 一致

    // 检查总量能否被机器数整除
    if target*int64(n) != total {
        return -1
    }

    var sm, res int64 = 0, 0
    for i := 0; i < n; i++ {
        l := target*int64(i) - sm
        sm = sm + int64(machines[i])
        r := target*int64(n-i-1) - total + sm
        // 更新最小移动次数
        m := l + r
        if l > m {
            m = l
        }
        if r > m {
            m = r
        }
        if m > res {
            res = m
        }
    }
    return int(res)
}
