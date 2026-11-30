// 357. 统计各位数字都不同的数字个数
// 用预计算数组直接返回，避免重复计算
impl Solution {
    pub fn count_numbers_with_unique_digits(n: i32) -> i32 {
        let unique_digit_counts = [1, 10, 91, 739, 5275, 32491, 168571, 712891, 2345851, 5611771, 8877691];
        unique_digit_counts[(n % 11) as usize]
    }
}
