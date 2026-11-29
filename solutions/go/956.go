// 956. Tallest Billboard
package sol

func abs956(x int) int {
    if x < 0 {
        return -x
    }
    return x
}

func tallestBillboard(rods []int) int {
    dp := map[int]int{0: 0} // 差值 d -> 较高一侧高度
    for _, x := range rods {
        temp := map[int]int{}
        for k, v := range dp {
            temp[k] = v // 快照遍历
        }
        for d, h := range temp {
            // 同侧叠加：差值增大为 d+x
            if v, ok := dp[d+x]; !ok || h > v {
                dp[d+x] = h
            }
            // 短的一侧 + x：差值变 abs(d-x)，较长侧高度增加 min(d,x)
            d2 := abs956(d - x)
            nv := h + d
            if x < d {
                nv = h + x
            }
            if v, ok := dp[d2]; !ok || nv > v {
                dp[d2] = nv
            }
        }
    }
    return dp[0]
}
