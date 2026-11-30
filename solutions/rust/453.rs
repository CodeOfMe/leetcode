// 453. Minimum Moves to Equal Array Elements
impl Solution {
    // 总和减去最小值的 n 倍即为解（用 i64 防溢出）
    pub fn min_moves(nums: Vec<i32>) -> i32 {
        let mut sum: i64 = 0;
        let mut mn = nums[0];
        for &x in &nums {
            sum += x as i64;
            if x < mn {
                mn = x;
            }
        }
        (sum - mn as i64 * nums.len() as i64) as i32
    }
}
