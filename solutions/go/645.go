// 645. Set Mismatch
package sol

// findErrorNums 统计次数：出现 2 次的是重复值，1..n 中次数为 0 的是缺失值
func findErrorNums(nums []int) []int {
	cnt := make([]int, len(nums)+1)
	for _, v := range nums {
		cnt[v]++
	}
	dup, miss := -1, -1
	for i := 1; i <= len(nums); i++ {
		if cnt[i] == 2 {
			dup = i
		}
		if cnt[i] == 0 {
			miss = i
		}
	}
	return []int{dup, miss}
}
