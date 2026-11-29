// 1154. Day of the Year
impl Solution {
    pub fn day_of_year(date: String) -> i32 {
        let cnt = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
        let p: Vec<&str> = date.split('-').collect();
        let y: i32 = p[0].parse().unwrap();
        let m: i32 = p[1].parse().unwrap();
        let d: i32 = p[2].parse().unwrap();
        let mut days = d;
        for i in 0..(m - 1) as usize {
            days += cnt[i];
        }
        if m > 2 {
            if y % 400 == 0 {
                days += 1;
            } else if y % 100 == 0 {
                // 非闰年
            } else if y % 4 == 0 {
                days += 1;
            }
        }
        days
    }
}
