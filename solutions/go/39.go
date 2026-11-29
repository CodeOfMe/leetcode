// 39. Combination Sum
package sol

// 迭代栈：每个状态记录 (当前和, 当前组合, 起始下标)，忠实还原 Python 的栈解法
func combinationSum(candidates []int, target int) [][]int {
	result := [][]int{}
	n := len(candidates)

	type state struct {
		sum   int
		path  []int
		right int
	}
	stack := []state{{0, []int{}, 0}}

	for len(stack) > 0 {
		cur := stack[len(stack)-1]
		stack = stack[:len(stack)-1]

		for i := cur.right; i < n; i++ {
			if cur.sum+candidates[i] < target {
				np := append([]int{}, cur.path...)
				np = append(np, candidates[i])
				stack = append(stack, state{cur.sum + candidates[i], np, i})
			} else if cur.sum+candidates[i] == target {
				sol := append([]int{}, cur.path...)
				sol = append(sol, candidates[i])
				result = append(result, sol)
			}
		}
	}
	return result
}
