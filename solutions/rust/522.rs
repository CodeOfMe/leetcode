// 522. Longest Uncommon Subsequence II
impl Solution {
    // 判断 s 是否为 t 的子序列
    fn find(s: &str, t: &str) -> bool {
        let sb = s.as_bytes();
        let ls = sb.len();
        if ls == 0 {
            return true;
        }
        let mut i = 0;
        for &c in t.as_bytes() {
            if c == sb[i] {
                i += 1;
                if i == ls {
                    return true;
                }
            }
        }
        false
    }

    // 按长度降序排序，优先检查较长的字符串；若某串只被自身包含，即为非公共子序列。
    pub fn find_lus_length(strs: Vec<String>) -> i32 {
        let mut arr = strs.clone();
        arr.sort_by(|a, b| b.len().cmp(&a.len())); // 长度降序
        for s in &arr {
            let mut cnt = 0;
            for t in &strs {
                if Self::find(s, t) {
                    cnt += 1;
                }
            }
            if cnt == 1 {
                return s.len() as i32; // 只有自身包含它
            }
        }
        -1
    }
}
