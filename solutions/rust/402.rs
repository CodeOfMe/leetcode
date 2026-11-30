// 402. Remove K Digits
impl Solution {
    pub fn remove_kdigits(num: String, k: i32) -> String {
        // 单调栈：若还能删(k>0)且栈顶比当前数字大就弹出栈顶，保证结果尽量小
        let mut out: Vec<char> = Vec::new();
        let mut k = k;
        for digit in num.chars() {
            while k > 0 && !out.is_empty() && *out.last().unwrap() > digit {
                out.pop();
                k -= 1;
            }
            out.push(digit);
        }
        // 若还有剩余 k，从末尾删掉
        while k > 0 && !out.is_empty() {
            out.pop();
            k -= 1;
        }
        // 去前导零，空则返回 "0"
        let s: String = out.into_iter().collect();
        let trimmed = s.trim_start_matches('0');
        if trimmed.is_empty() {
            "0".to_string()
        } else {
            trimmed.to_string()
        }
    }
}
