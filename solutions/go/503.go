// 503. Next Greater Element II
package sol

func nextGreaterElements(nums []int) []int {
    // 单调栈 + 遍历两次数组处理环形。stack 存索引，res 初始化为 -1。
    n := len(nums)
    res := make([]int, n)
    for i := range res {
        res[i] = -1
    }
    stack := []int{}
    for j := 0; j < 2; j++ {
        for i := 0; i < n; i++ {
            for len(stack) > 0 && nums[stack[len(stack)-1]] < nums[i] {
                res[stack[len(stack)-1]] = nums[i]
                stack = stack[:len(stack)-1]
            }
            if j == 1 && len(stack) == 0 {
                break
            }
            stack = append(stack, i)
        }
    }
    return res
}
