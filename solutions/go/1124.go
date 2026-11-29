// 1124. Longest Well-Performing Interval
package sol

func longestWPI(hours []int) int {
    res, score := 0, 0
    seen := map[int]int{} // 分数 -> 首次出现的索引
    for i, h := range hours {
        if h > 8 {
            score++
        } else {
            score--
        }
        if score > 0 {
            res = i + 1
        }
        if _, ok := seen[score]; !ok {
            seen[score] = i // setdefault
        }
        if j, ok := seen[score-1]; ok {
            if i-j > res {
                res = i - j
            }
        }
    }
    return res
}
