// 898. Bitwise ORs of Subarrays
package sol

func subarrayBitwiseORs(A []int) int {
	nums := map[int]bool{} // 所有子数组 OR 的去重集合
	pre := map[int]bool{}   // 以“上一个元素”结尾的 OR 值集合
	for _, a := range A {
		cur := map[int]bool{a: true} // {a}
		for num := range pre {
			cur[num|a] = true // {num | a}
		}
		for v := range cur {
			nums[v] = true // nums |= cur
		}
		pre = cur
	}
	return len(nums)
}
