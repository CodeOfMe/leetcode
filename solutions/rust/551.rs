// 551. Student Attendance Record I
impl Solution {
    // 包含 "LLL" 或 'A' 出现超过一次即不合格
    pub fn check_record(s: String) -> bool {
        let mut a_count = 0;
        let mut l_run = 0;
        for c in s.chars() {
            if c == 'A' {
                a_count += 1;
                if a_count > 1 {
                    return false;
                }
                l_run = 0;
            } else if c == 'L' {
                l_run += 1;
                if l_run >= 3 {
                    // 等价于出现 "LLL"
                    return false;
                }
            } else {
                l_run = 0;
            }
        }
        true
    }
}
