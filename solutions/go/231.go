// 231. Power of Two
package sol

// 逐个枚举 2 的幂，直到超过 n 为止
func isPowerOfTwo(n int) bool {
    var p int64 = 1
    for p <= int64(n) {
        if p == int64(n) {
            return true
        }
        p *= 2
    }
    return false
}
