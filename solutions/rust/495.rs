// 495. Teemo Attacking
impl Solution {
    pub fn find_poisoned_duration(time_series: Vec<i32>, poison_duration: i32) -> i32 {
        // 排序后逐段累加：每段贡献 (本次结束点 - 上一结束点)，重叠被裁剪。
        let mut ts = time_series;
        ts.sort_unstable();
        let mut result = 0;
        let mut upper_limit = 0;
        for time in ts {
            if time > upper_limit {
                upper_limit = time;
            }
            result += time + poison_duration - upper_limit;
            upper_limit = time + poison_duration;
        }
        result
    }
}
