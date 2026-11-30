// 905. Sort Array By Parity
package sol

// 先放所有偶数，再放所有奇数，返回新数组。
// 注意负数取模：Go 里 a%2 != 0 即为奇数（与 Python 的 a%2 真值一致）。
func sortArrayByParity(A []int) []int {
    res := make([]int, 0, len(A))
    for _, a := range A {
        if a%2 == 0 {
            res = append(res, a) // 偶数在前
        }
    }
    for _, a := range A {
        if a%2 != 0 {
            res = append(res, a) // 奇数在后
        }
    }
    return res
}
