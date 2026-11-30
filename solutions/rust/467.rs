// 467. Unique Substrings in Wraparound String
impl Solution {
    // 统计每个字符作为结尾的最长缠绕子串长度，最后求和。
    // Python 的 (ord(j)-ord(i)) % 26 == 1 对负数取模非负，等价于 diff==1 或 diff==-25（z->a）。
    pub fn find_substring_in_wrapround_string(p: String) -> i32 {
        let b = p.as_bytes();
        let mut res = vec![0i32; 26];
        // 初始化：出现过的字符至少为 1（对应 Python 的 {i:1 for i in p}）
        for &c in b.iter() {
            res[(c - b'a') as usize] = 1;
        }

        let mut l = 1i32;
        for i in 0..b.len().saturating_sub(1) {
            let diff = b[i + 1] as i32 - b[i] as i32;
            // 判断是否构成缠绕序列，并更新当前子串长度
            l = if diff == 1 || diff == -25 { l + 1 } else { 1 };
            // 更新结果数组中每个字符的最大子串长度
            let idx = (b[i + 1] - b'a') as usize;
            res[idx] = res[idx].max(l);
        }

        res.iter().sum()
    }
}
