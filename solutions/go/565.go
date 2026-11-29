// 565. Array Nesting
package sol

// 沿 nums[i] 跳转构成若干环，返回最长环的长度
func arrayNesting(nums []int) int {
	visited := make([]bool, len(nums))
	best := 0
	for i := 0; i < len(nums); i++ {
		if visited[i] {
			continue // 该下标已属于某个处理过的环
		}
		start := i
		length := 1 // 环的第一个节点计数为 1
		visited[i] = true
		for nums[i] != start { // 未回到起点就继续
			length++
			i = nums[i] // 跳到下一个位置
			visited[i] = true
		}
		if length > best {
			best = length
		}
	}
	return best // 所有环的最大长度
}
