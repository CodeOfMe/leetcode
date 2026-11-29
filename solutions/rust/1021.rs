// 1021. Remove Outermost Parentheses
impl Solution {
    // 逐字符扫描，左右括号数相等得到一个原子，去掉其最外层括号
    pub fn remove_outer_parentheses(s: String) -> String {
        let mut l = 0;
        let mut r = 0;
        let mut res = String::new();
        let bytes = s.as_bytes();
        let mut cur_start = 0usize;
        for i in 0..bytes.len() {
            let c = bytes[i];
            if c == b'(' {
                l += 1;
            } else if c == b')' {
                r += 1;
            }
            if l == r {
                // 原子为 s[cur_start..=i]，去掉首尾追加 s[cur_start+1 .. i]
                res.push_str(&s[cur_start + 1..i]);
                cur_start = i + 1;
            }
        }
        res
    }
}
