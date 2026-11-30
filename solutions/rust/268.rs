// 268. Missing Number
impl Solution {
    // 解题思路：等差数列求和公式算出 0..n 总和，减去数组实际之和即为缺失的数字
    pub fn missing_number(nums: Vec<i32>) -> i32 {
        let n = nums.len() as i32;
        let total_sum = n * (n + 1) / 2;
        let actual_sum: i32 = nums.iter().sum();
        total_sum - actual_sum
    }
}
