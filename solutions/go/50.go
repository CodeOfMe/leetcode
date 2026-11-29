// 50. Pow(x, n)
package sol

func myPow(x float64, n int) float64 {
    // 快速幂：递归计算 x 的 n 次方。用 int64 避免 n 取反溢出。
    return powRec(x, int64(n))
}

func powRec(x float64, n int64) float64 {
    if n < 0 {
        // 指数为负，取反并把基数换成 1/x
        n = -n
        x = 1.0 / x
    }
    if n == 0 {
        return 1.0 // 任何数的 0 次方都是 1
    }
    half := powRec(x, n/2)
    // n 为偶数返回 half*half，否则再乘一个 x
    if n%2 == 1 {
        return x * half * half
    }
    return half * half
}
