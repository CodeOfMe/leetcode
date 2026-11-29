// 1207. Unique Number of Occurrences
package sol

// 统计每个数字出现次数，再检查这些次数是否唯一
func uniqueOccurrences(arr []int) bool {
    cnt := map[int]int{}
    for _, x := range arr {
        cnt[x]++
    }
    seen := map[int]bool{}
    for _, v := range cnt {
        if seen[v] {
            return false // 次数重复
        }
        seen[v] = true
    }
    return true
}
