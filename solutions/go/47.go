// 47. Permutations II
package sol

import "sort"

func permuteUnique(nums []int) [][]int {
    // Python 版用集合去重生成全部不重复排列。这里先排序，再在回溯时对同一层重复值剪枝。
    sort.Ints(nums)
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
            if used[i] {
                continue
            }
            // 跳过同一层重复值与前一个未被使用的相同值
            if i > 0 && nums[i] == nums[i-1] && !used[i-1] {
                continue
            }
            used[i] = true
            path = append(path, nums[i])
            backtrack(depth + 1)
            path = path[:len(path)-1]
            used[i] = false
        }
    }
    backtrack(0)
    return res
}
