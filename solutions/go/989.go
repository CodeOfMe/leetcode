// 989. Add to Array-Form of Integer
package sol

func addToArrayForm(A []int, K int) []int {
    // 从末位开始把 K 逐位加进去
    for i := len(A) - 1; i >= 0; i-- {
        t := A[i] + K
        A[i] = t % 10
        K = t / 10
    }
    if K == 0 {
        return A
    }
    // 剩余 K 转成数字序列，再前插到 A 前
    var head []int
    for K > 0 {
        head = append([]int{K % 10}, head...)
        K /= 10
    }
    return append(head, A...)
}
