// 831. Masking Personal Information
impl Solution {
    pub fn mask_pii(s: String) -> String {
        // 邮箱：含 '@'
        if s.contains('@') {
            let low = s.to_lowercase();
            let at = low.find('@').unwrap();
            let name = &low[..at];
            let first = name.chars().next().unwrap();
            let last = name.chars().last().unwrap();
            return format!("{}*****{}@{}", first, last, &low[at + 1..]);
        }
        // 电话：仅提取数字
        let digits: String = s.chars().filter(|c| c.is_ascii_digit()).collect();
        let dn = digits.len();
        let last4 = &digits[dn - 4..];
        if dn > 10 {
            format!("+{}-***-***-", "*".repeat(dn - 10)) + last4
        } else {
            format!("***-***-{}", last4)
        }
    }
}
