// 761. Special Binary String
impl Solution {
    pub fn make_largest_special(s: String) -> String {
        // 特殊串递归构造：扫描 s，count 归零处切出一个 "1...0" 子串，
        // 递归处理其内部，得到 '1' + 内部最大值 + '0'；最后升序排序再反转拼接。
        let bytes = s.as_bytes();
        let mut res: Vec<String> = Vec::new();
        let mut count = 0i32;
        let mut i = 0usize;
        for j in 0..bytes.len() {
            count += if bytes[j] == b'1' { 1 } else { -1 };
            if count == 0 {
                let inner = &s[i + 1..j];
                res.push(format!("1{}0", Self::make_largest_special(inner.to_string())));
                i = j + 1;
            }
        }
        // 升序排序后反转（即降序）拼接，得到最大值
        res.sort();
        res.reverse();
        res.concat()
    }
}
