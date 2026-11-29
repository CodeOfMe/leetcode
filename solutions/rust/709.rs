// 709. To Lower Case
impl Solution {
    // 把大写字母转成小写，其它字符不变
    pub fn to_lower_case(s: String) -> String {
        s.chars()
            .map(|c| {
                if (c as u32) >= 65 && (c as u32) <= 90 {
                    char::from_u32(c as u32 + 32).unwrap()
                } else {
                    c
                }
            })
            .collect()
    }
}
