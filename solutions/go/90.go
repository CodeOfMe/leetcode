// 90. Subsets II
package sol

import "sort"

// 返回所有不重复子集：排序后回溯，同层跳过重复值实现去重
func subsetsWithDup(nums []int) [][]int {
    sort.Ints(nums)
    res := [][]int{}
    backtrack(nums, 0, []int{}, &res)
    return res
}

func backtrack(nums []int, start int, path []int, res *[][]int) {
    // 当前路径即为一个子集
    cp := make([]int, len(path))
    copy(cp, path)
    *res = append(*res, cp)

    for i := start; i < len(nums); i++ {
        if i > start && nums[i] == nums[i-1] {
            continue // 同层去重
        }
        backtrack(nums, i+1, append(path, nums[i]), res)
    }
}
