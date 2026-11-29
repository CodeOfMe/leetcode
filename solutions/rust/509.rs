// 509. Fibonacci Number
impl Solution {
    // 递归计算斐波那契数列第 N 项：N>1 时为 fib(N-1)+fib(N-2)，否则直接返回 N。
    pub fn fib(n: i32) -> i32 {
        if n > 1 {
            Self::fib(n - 1) + Self::fib(n - 2)
        } else {
            n
        }
    }
}
