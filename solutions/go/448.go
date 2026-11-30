// 448. Find All Numbers Disappeared in an Array
package sol

// 标记出现过的数，收集 1..n 中缺失的（与 Python 集合差等价）
func findDisappearedNumbers(nums []int) []int {
    n := len(nums)
    seen := make([]bool, n+1)
    for _, x := range nums {
        seen[x] = true
    }
    res := []int{}
    for x := 1; x <= n; x++ {
        if !seen[x] {
            res = append(res, x)
        }
    }
    return res
}
