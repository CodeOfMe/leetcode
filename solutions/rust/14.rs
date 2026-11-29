// 14. Longest Common Prefix
impl Solution {
    // 逐列比较：只要所有串在 j 位置存在且字符相同，前缀长度 j 就 +1
    pub fn longest_common_prefix(strs: Vec<String>) -> String {
        let mut j: usize = 0;
        let n = strs.len();
        while n > 0 {
            let mut ok = true;
            for i in 1..n {
                if strs[i].len() <= j || strs[i].as_bytes()[j] != strs[i - 1].as_bytes()[j] {
                    ok = false;
                    break;
                }
            }
            if !ok || strs[0].len() <= j {
                break;
            }
            j += 1;
        }
        strs[0][..j].to_string()
    }
}
