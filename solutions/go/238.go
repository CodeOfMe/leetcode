// 238. Product of Array Except Self
package sol

func productExceptSelf(nums []int) []int {
    // 先正向算前缀积存入结果，再反向乘上后缀积
    n := len(nums)
    res := make([]int, n)
    m := 1
    for i := 0; i < n; i++ { // 计算前缀积
        res[i] = m
        m *= nums[i]
    }
    m = 1
    for i := n - 1; i >= 0; i-- { // 结果 = 前缀积 * 后缀积
        res[i] *= m
        m *= nums[i]
    }
    return res
}
