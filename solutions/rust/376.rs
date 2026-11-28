// 376. Wiggle Subsequence
impl Solution {
    // 摆动子序列：统计相邻差符号交替变化的次数（忽略相等）
    pub fn wiggle_max_length(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n <= 2 {
            if n == 0 {
                return 0;
            }
            if n == 1 {
                return 1;
            }
            return if nums[0] == nums[1] { 1 } else { 2 };
        }
        // inc: 上一次差的方向，1 升 -1 降 0 未确定
        let mut inc = 0i32;
        if nums[0] != nums[1] {
            inc = if nums[0] < nums[1] { 1 } else { -1 };
        }
        let mut cnt = if inc != 0 { 2 } else { 1 };
        for i in 2..n {
            let dir = if nums[i - 1] < nums[i] { 1 } else { -1 };
            if nums[i - 1] != nums[i] && (inc == 0 || inc != dir) {
                inc = dir;
                cnt += 1;
            }
        }
        cnt
    }
}
