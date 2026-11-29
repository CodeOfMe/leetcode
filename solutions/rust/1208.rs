// 1208. Get Equal Substrings Within Budget
impl Solution {
    // 滑动窗口：在总花费不超过 mx 的前提下，求最长子串长度
    pub fn equal_substring(s: String, t: String, mut mx: i32) -> i32 {
        let sb = s.as_bytes();
        let tb = t.as_bytes();
        let n = sb.len();
        let mut i: i32 = 0;
        let mut j: i32 = 0;
        while (j as usize) < n {
            mx -= (sb[j as usize] as i32 - tb[j as usize] as i32).abs();
            if mx < 0 {
                // 预算不足，缩小左边界并恢复对应消耗
                mx += (sb[i as usize] as i32 - tb[i as usize] as i32).abs();
                i += 1;
            }
            j += 1;
        }
        j - i
    }
}
