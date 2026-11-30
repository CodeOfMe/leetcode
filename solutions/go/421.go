// 421. 数组中两个数的最大异或值
package sol

func findMaximumXOR(nums []int) int {
	ans := 0
	for bit := 30; bit >= 0; bit-- {
		// 将当前的 ans 左移一位，相当于在二进制表示中增加一个 0
		ans <<= 1
		// 尝试将当前位设置为 1，并记录是否可以形成最大异或值
		attempt := ans | 1
		// 使用集合存储前缀值
		prefix := map[int]bool{}
		for _, x := range nums {
			// 计算当前 x 在第 bit 位的前缀值
			p := x >> bit
			// 如果存在一个之前出现过的前缀，与尝试值异或后等于 ans，则更新最大结果
			if prefix[attempt^p] {
				ans = attempt
				break
			}
			// 将当前前缀添加到集合中
			prefix[p] = true
		}
	}
	return ans
}
