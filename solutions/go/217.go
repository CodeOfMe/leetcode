// 217. Contains Duplicate
package sol

// 用哈希集合模拟 Python 的 dict 判重
func containsDuplicate(nums []int) bool {
    seen := map[int]bool{}
    for _, x := range nums {
        if seen[x] {
            return true
        }
        seen[x] = true
    }
    return false
}
