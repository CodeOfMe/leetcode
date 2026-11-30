// 219. Contains Duplicate II
package sol

// 用字典记录每个数字最后出现的位置
func containsNearbyDuplicate(nums []int, k int) bool {
    last := map[int]int{}
    for i, num := range nums {
        if j, ok := last[num]; ok && i-j <= k {
            return true
        }
        last[num] = i
    }
    return false
}
