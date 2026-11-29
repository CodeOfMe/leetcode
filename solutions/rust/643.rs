// 643. 含有 K 个元素的最大平均值子数组
impl Solution {
    // 定长滑动窗口：维护窗口和，求最大均值
    pub fn find_max_average(nums: Vec<i32>, k: i32) -> f64 {
        let k = k as usize;
        let mut window_sum: i64 = 0;
        for i in 0..k {
            window_sum += nums[i] as i64;
        }
        let mut max_avg = window_sum as f64 / k as f64;
        let mut j = 0usize;
        for i in k..nums.len() {
            window_sum += nums[i] as i64;
            window_sum -= nums[j] as i64;
            let curr_avg = window_sum as f64 / k as f64;
            if curr_avg > max_avg {
                max_avg = curr_avg;
            }
            j += 1;
        }
        max_avg
    }
}
