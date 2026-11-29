// 594. Longest Harmonious Subsequence
package sol

// findLHS 统计每个值出现次数，取相邻值对的长度最大值
func findLHS(nums []int) int {
    dic := map[int]int{}
    for _, num := range nums {
        dic[num]++
    }
    res := 0
    for k, v := range dic {
        if c, ok := dic[k+1]; ok {
            if v+c > res {
                res = v + c
            }
        }
    }
    return res
}
