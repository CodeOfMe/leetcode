// 504. Base 7
impl Solution {
    pub fn convert_to_base7(num: i32) -> String {
        // 前导：正数空、零为 "0"、负数加负号；随后取绝对值循环取模 7。
        let lead = if num > 0 {
            ""
        } else if num == 0 {
            "0"
        } else {
            "-"
        };

        let mut n = num.abs();
        let mut res: Vec<i32> = Vec::new();
        while n != 0 {
            res.push(n % 7);
            n /= 7;
        }
        let mut out = String::from(lead);
        for &c in res.iter().rev() {
            out.push_str(&c.to_string());
        }
        out
    }
}
