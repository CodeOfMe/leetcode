// 494. Target Sum
package sol

func findTargetSumWays(nums []int, target int) int {
    // 字典 {当前和: 方案数}，逐元素向 +/- 两个方向转移，最终取和为 0 的方案数。
    d := map[int]int{target: 1}
    for _, x := range nums {
        nd := map[int]int{}
        for k, v := range d {
            nd[k+x] += v
            nd[k-x] += v
        }
        d = nd
    }
    return d[0]
}
