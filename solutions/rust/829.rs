// 829. Consecutive Numbers Sum
impl Solution {
    pub fn consecutive_numbers_sum(n: i32) -> i32 {
        let mut cnt = 0;
        let mut d: i64 = 1;
        loop {
            let diff = d * (d - 1) / 2; // 前 d 项增量之和
            let nd = n as i64 - diff;   // 剩余需均分给 d 项的部分
            if nd <= 0 {
                break;
            }
            if nd % d == 0 {
                cnt += 1;
            }
            d += 1;
        }
        cnt
    }
}
