// 1018. Binary Prefix Divisible By 5
package sol

// prefixesDivBy5 逐个前缀判断能否被 5 整除。每步只对 5 取模避免溢出。
func prefixesDivBy5(A []int) []bool {
    n := len(A)
    res := make([]bool, n)
    num := 0
    for i := 0; i < n; i++ {
        num = ((num << 1) + A[i]) % 5
        res[i] = num%5 == 0
    }
    return res
}
