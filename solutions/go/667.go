// 667. Beautiful Arrangement II
package sol

// constructArray 构造 1..n 的排列，使相邻元素之差恰好覆盖 k 个不同值
func constructArray(n int, k int) []int {
    res := make([]int, n)
    left, right := 0, n+1
    for i := 0; i < n; i++ {
        // k 用完后按奇偶性填充剩余递增/递减序列
        if k == 1 {
            if i%2 == 0 {
                for ; i < n; i++ {
                    right--
                    res[i] = right
                }
            } else {
                for ; i < n; i++ {
                    left++
                    res[i] = left
                }
            }
            return res
        }
        // 否则按奇偶交替取两端，同时减少 k
        if i%2 != 0 {
            right--
            res[i] = right
        } else {
            left++
            res[i] = left
        }
        k--
    }
    return res
}
