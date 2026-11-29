// 45. Jump Game II
package sol

func jump(nums []int) int {
    // last: 当前这一跳能到达的最远距离; cur: 下一跳能到达的最远; jump: 跳数
    last, cur, jumps, i := 0, 0, 0, 0
    for cur < len(nums)-1 {
        // 遍历当前跳范围内所有点，更新下一跳能到达的最远距离
        for i <= last {
            if i+nums[i] > cur {
                cur = i + nums[i]
            }
            i++
        }
        last = cur
        jumps++
    }
    return jumps
}
