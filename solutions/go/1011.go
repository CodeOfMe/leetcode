// 1011. Capacity To Ship Packages Within D Days
package sol

// shipWithinDays 二分最小最大载重量。check 返回载重 mx 时所需天数。
func shipWithinDays(weights []int, D int) int {
    check := func(mx int) int {
        days, cur := 1, 0
        for _, w := range weights {
            if cur+w <= mx {
                cur += w
            } else {
                days++
                cur = w
            }
        }
        return days
    }
    mx, sum := 0, 0
    for _, w := range weights {
        if w > mx {
            mx = w
        }
        sum += w
    }
    l, r := mx, sum
    for l < r {
        mid := l + (r-l)/2
        if check(mid) <= D {
            r = mid
        } else {
            l = mid + 1
        }
    }
    return r
}
