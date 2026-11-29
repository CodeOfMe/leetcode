// 539. Minimum Time Difference
impl Solution {
    // 忠实移植 Python：每个时间转分钟，排序后求相邻最小差，并考虑跨午夜。
    fn get_minute(t: &str) -> i32 {
        let h: i32 = t[0..2].parse().unwrap();
        let m: i32 = t[3..5].parse().unwrap();
        h * 60 + m
    }

    pub fn find_min_difference(time_points: Vec<String>) -> i32 {
        let mut tp: Vec<i32> = time_points.iter().map(|t| Self::get_minute(t)).collect();
        tp.sort_unstable();
        let n = tp.len();
        let mut mn = i32::MAX;
        for i in 0..n - 1 {
            let d = tp[i + 1] - tp[i];
            if d < mn { mn = d; }
            if mn == 0 { return 0; }
        }
        let wrap = 1440 + tp[0] - tp[n - 1];
        mn.min(wrap)
    }
}
