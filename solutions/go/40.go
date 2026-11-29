// 40. Combination Sum II
package sol
import "sort"

// 忠实还原 Python 的 dfs：每次从候选列表里移除选中的元素再递归，
// 用 path 去重保证组合唯一，i>1 且相邻相等时跳过。
func combinationSum2(candidates []int, target int) [][]int {
	res := [][]int{}
	sorted := append([]int{}, candidates...)
	sort.Ints(sorted)
	dfs(sorted, target, 0, []int{}, &res)
	return res
}

func pathInRes(res *[][]int, path []int) bool {
	for _, r := range *res {
		if len(r) != len(path) {
			continue
		}
		same := true
		for k := range r {
			if r[k] != path[k] {
				same = false
				break
			}
		}
		if same {
			return true
		}
	}
	return false
}

func dfs(nums []int, target, index int, path []int, res *[][]int) {
	if target < 0 {
		return
	}
	if target == 0 {
		if !pathInRes(res, path) {
			*res = append(*res, append([]int{}, path...))
		}
		return
	}
	for i := index; i < len(nums); i++ {
		if i > 1 && nums[i] == nums[i-1] {
			continue
		}
		// 构造 nums[:i] + nums[i+1:]（移除下标 i 的元素）
		sub := append([]int{}, nums[:i]...)
		sub = append(sub, nums[i+1:]...)
		npath := append([]int{}, path...)
		npath = append(npath, nums[i])
		dfs(sub, target-nums[i], i, npath, res)
	}
}
