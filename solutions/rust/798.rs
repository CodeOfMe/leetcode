// 798. Smallest Rotation with Highest Score
impl Solution {
    pub fn best_rotation(nums: Vec<i32>) -> i32 {
        // 用差分数组统计每个旋转的得分，返回得分最高的最小旋转下标。
        let n = nums.len();
        let n_i = n as i64;
        let mut change = vec![1i64; n];
        for i in 0..n {
            let a = nums[i] as i64;
            // Python 的 % 对负数是向下取整，这里手动归一化到 [0, N)
            let idx = (((i as i64) - a + 1) % n_i + n_i) % n_i;
            change[idx as usize] -= 1;
        }
        // 前缀和得到每个旋转的得分
        for i in 1..n {
            change[i] += change[i - 1];
        }
        // 返回最大值首次出现的下标
        let mut best = 0usize;
        for i in 1..n {
            if change[i] > change[best] {
                best = i;
            }
        }
        best as i32
    }
}
