// 169. Majority Element
package sol

// majorityElement 统计每个数字出现次数，返回出现次数最多的数字（对应 Python 的 dict + max）。
func majorityElement(nums []int) int {
    cnt := map[int]int{}
    best, bestCount := 0, 0
    for _, num := range nums {
        cnt[num]++
        c := cnt[num]
        // 只在严格更大时更新，复现 Python max 取首个达到最大计数的键
        if c > bestCount {
            bestCount = c
            best = num
        }
    }
    return best
}
