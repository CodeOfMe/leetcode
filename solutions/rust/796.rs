// 796. Rotate String
impl Solution {
    pub fn rotate_string(s: String, goal: String) -> bool {
        // 把 s 循环左移若干位后是否与 goal 相同。
        let a: Vec<char> = s.chars().collect();
        let b: Vec<char> = goal.chars().collect();
        let n = a.len();
        // 枚举所有旋转，判断是否存在等于 goal 的。
        for i in 0..n {
            let rotated: Vec<char> = a[i..].iter().chain(a[..i].iter()).copied().collect();
            if rotated == b {
                return true;
            }
        }
        false
    }
}
