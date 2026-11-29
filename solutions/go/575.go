// 575. Distribute Candies
package sol

// distributeCandies 计算唯一糖果种类数，与总数一半取较小者
func distributeCandies(candies []int) int {
    // 计算唯一糖果种类数
    seen := map[int]bool{}
    for _, c := range candies {
        seen[c] = true
    }
    uniqueCandies := len(seen)

    // 种类数不超过一半就全拿，否则最多只能拿一半
    if uniqueCandies <= len(candies)/2 {
        return uniqueCandies
    }
    return len(candies) / 2
}
