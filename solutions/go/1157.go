// 1157. Online Majority Element In Subarray
package sol

import "sort"

// dp[v] = 元素 v 的出现位置列表（递增）；occur = 按频率降序的 (频率, 值)
type Occ struct{ freq, val int }

type MajorityChecker struct {
    dp    map[int][]int
    occur []Occ
}

func Constructor(arr []int) MajorityChecker {
    dp := map[int][]int{}
    for i, v := range arr {
        dp[v] = append(dp[v], i)
    }
    var occur []Occ
    for k, v := range dp {
        occur = append(occur, Occ{len(v), k})
    }
    sort.Slice(occur, func(i, j int) bool { return occur[i].freq > occur[j].freq })
    return MajorityChecker{dp, occur}
}

func (mc *MajorityChecker) Query(left int, right int, threshold int) int {
    for _, o := range mc.occur {
        if o.freq < threshold {
            break
        }
        l := mc.dp[o.val]
        // bisect_left / bisect_right 统计 [left,right] 内个数
        lo := sort.SearchInts(l, left)
        hi := sort.SearchInts(l, right+1)
        if hi-lo >= threshold {
            return o.val
        }
    }
    return -1
}
