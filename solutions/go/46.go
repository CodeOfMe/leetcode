// 46. Permutations
package sol

func permute(nums []int) [][]int {
    // Python 版直接用 itertools.permutations。这里用标准回溯法生成全部排列。
    res := [][]int{}
    used := make([]bool, len(nums))
    path := []int{}
    var backtrack func(depth int)
    backtrack = func(depth int) {
        if depth == len(nums) {
            cp := append([]int{}, path...)
            res = append(res, cp)
            return
        }
        for i := range nums {
            if !used[i] {
                used[i] = true
                path = append(path, nums[i])
                backtrack(depth + 1)
                path = path[:len(path)-1]
                used[i] = false
            }
        }
    }
    backtrack(0)
    return res
}
