// 509. Fibonacci Number
package sol

// 递归计算斐波那契数列第 N 项：N>1 时为 fib(N-1)+fib(N-2)，否则直接返回 N。
func fib(n int) int {
    if n > 1 {
        return fib(n-1) + fib(n-2)
    }
    return n
}
