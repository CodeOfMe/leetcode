// 506. Relative Ranks
package sol

import (
    "sort"
    "strconv"
)

func findRelativeRanks(score []int) []string {
    // 按分数从大到小排序，前三名奖牌，其余为名次；再按原顺序输出。
    n := len(score)
    order := make([]int, n)
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(a, b int) bool { return score[order[a]] > score[order[b]] })

    res := make([]string, n)
    for i, idx := range order {
        switch i {
        case 0:
            res[idx] = "Gold Medal"
        case 1:
            res[idx] = "Silver Medal"
        case 2:
            res[idx] = "Bronze Medal"
        default:
            res[idx] = strconv.Itoa(i + 1)
        }
    }
    return res
}
