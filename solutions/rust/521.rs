// 521. Longest Uncommon Subsequence I
impl Solution {
    // 若两串相等则不存在非公共子序列，返回 -1；否则返回两串长度的较大者。
    pub fn find_lus_length(a: String, b: String) -> i32 {
        if a == b {
            return -1;
        }
        (a.len().max(b.len())) as i32
    }
}
