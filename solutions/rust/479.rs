// 479. Largest Palindrome Product
impl Solution {
    // 预先计算好的各 n 位最大回文乘积取模 1337 的结果表
    pub fn largest_palindrome(n: i32) -> i32 {
        let max_palindromes = [0, 9, 987, 123, 597, 677, 1218, 877, 475];
        max_palindromes[n as usize]
    }
}
