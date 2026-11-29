// 738. Monotone Increasing Digits
impl Solution {
    pub fn monotone_increasing_digits(n: i32) -> i32 {
        // 从右向左调整：一旦发现某位比前一位小，则前一位减 1，其右侧全部变 9
        let digits: Vec<u8> = n.to_string().into_bytes();
        let len = digits.len();
        let mut pos = 0usize;
        for i in 1..len {
            if digits[i] < digits[i - 1] {
                // 需要调整：n[:pos] + (n[pos]-1) + 若干个 '9'
                let head: String = digits[..pos].iter().map(|&c| c as char).collect();
                let d = (digits[pos] - b'0') as i32;
                let mut tail = String::new();
                if d > 1 {
                    tail.push_str(&(d - 1).to_string());
                }
                tail.push_str(&"9".repeat(len - 1 - pos));
                let s = format!("{}{}", head, tail);
                return s.parse::<i32>().unwrap();
            } else if digits[i] != digits[i - 1] {
                // 记录第一个不满足单调递增（严格相等段）的位置
                pos = i;
            }
        }
        n
    }
}
