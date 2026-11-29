// 128. Longest Consecutive Sequence
package sol

// longestConsecutive 用 map 去重，仅从每段起点向后延伸，O(n)
func longestConsecutive(nums []int) int {
    items := make(map[int]bool, len(nums))
    for _, v := range nums {
        items[v] = true
    }
    res := 0
    for num := range items {
        // num-1 不在集合中，说明 num 是某段连续序列的起点
        if !items[num-1] {
            cur := 1
            for items[num+1] {
                num++
                cur++
            }
            if cur > res {
                res = cur
            }
        }
    }
    return res
}
