// 260. Single Number III
package sol

// 统计每个元素出现次数，返回只出现一次的两个数（按首次出现顺序，与 Counter 一致）
func singleNumber(nums []int) []int {
    cnt := map[int]int{}
    order := []int{} // 记录首次出现顺序
    for _, x := range nums {
        if _, ok := cnt[x]; !ok {
            order = append(order, x)
        }
        cnt[x]++
    }
    res := []int{}
    for _, x := range order {
        if cnt[x] == 1 {
            res = append(res, x)
        }
    }
    return res
}
