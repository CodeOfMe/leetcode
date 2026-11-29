// 485. Max Consecutive Ones
impl Solution {
    // cons[0] 当前最大长度，cons[1] 当前连续 1 的长度
    pub fn find_max_consecutive_ones(nums: Vec<i32>) -> i32 {
        let mut cons = [0i32, 0];
        for num in &nums {
            if *num == 1 {
                cons[1] += 1;
            } else {
                cons[1] = 0;
            }
            cons[0] = cons[0].max(cons[1]);
        }
        cons[0]
    }
}
