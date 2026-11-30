// 907. Sum of Subarray Minimums
package sol

// 单调栈：对每个元素 cur，找出它作为最小值的子数组个数。
// 前后加哨兵（取最小整数，等价于 Python 的 -inf，因 A[i] >= 1）。
// 当当前值小于栈顶时弹出栈顶 cur，其贡献为 A[cur] * (i - cur) * (cur - 新栈顶)。
// 累加用 int64 防溢出，最后对 1e9+7 取模。
func sumSubarrayMins(A []int) int {
    const MOD = 1000000007
    const NEG = -2147483648
    ext := make([]int, 0, len(A)+2)
    ext = append(ext, NEG)
    ext = append(ext, A...)
    ext = append(ext, NEG)

    var res int64 = 0
    stack := []int{}
    for i := 0; i < len(ext); i++ {
        for len(stack) > 0 && ext[stack[len(stack)-1]] > ext[i] {
            cur := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            res += int64(ext[cur]) * int64(i-cur) * int64(cur-stack[len(stack)-1])
        }
        stack = append(stack, i)
    }
    return int(res % MOD)
}
