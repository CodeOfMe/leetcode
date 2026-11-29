// 949. Largest Time for Given Digits
impl Solution {
    pub fn largest_time_from_digits(arr: Vec<i32>) -> String {
        // 枚举 4 个数字的全部排列，取合法最大时间
        let a = &arr;
        let (mut h, mut m): (i32, i32) = (-1, -1);
        for ai in 0..4 {
            for bi in 0..4 {
                if bi == ai { continue; }
                for ci in 0..4 {
                    if ci == ai || ci == bi { continue; }
                    let di = 6 - ai - bi - ci;
                    let hh = a[ai] * 10 + a[bi];
                    let mm = a[ci] * 10 + a[di];
                    if hh <= 23 && mm <= 59 && (hh > h || (hh == h && mm > m)) {
                        h = hh; m = mm;
                    }
                }
            }
        }
        if h < 0 {
            return String::new(); // 无合法时间
        }
        format!("{:02}:{:02}", h, m)
    }
}
