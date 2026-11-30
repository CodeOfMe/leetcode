// 1006. Clumsy Factorial
impl Solution {
    pub fn clumsy(n: i32) -> i32 {
        // 根据 N 的值计算笨拙阶乘运算序列的结果
        if n <= 2 {
            n // N 小于等于 2，直接返回 N
        } else if n <= 4 {
            n + 3 // N 小于等于 4，返回 N+3
        } else if n % 4 == 0 {
            n + 1 // 能被 4 整除，返回 N+1
        } else if n % 4 <= 2 {
            n + 2 // 余数小于等于 2，返回 N+2
        } else {
            n - 1 // 其他情况返回 N-1
        }
    }
}
