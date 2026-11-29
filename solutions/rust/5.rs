// 5. Longest Palindromic Substring
impl Solution {
    // 检查并扩展回文子串的辅助函数：从 (l,r) 向两边扩张，返回半开区间 [l+1, r)
    fn check(s: &[u8], l: i32, r: i32) -> (i32, i32) {
        let n = s.len() as i32;
        let (mut l, mut r) = (l, r);
        while l >= 0 && r < n && s[l as usize] == s[r as usize] {
            l -= 1;
            r += 1;
        }
        (l + 1, r)
    }

    pub fn longest_palindrome(s: String) -> String {
        let b = s.into_bytes();
        let n = b.len() as i32;
        let (mut bl, mut br, mut best) = (0, 0, -1); // 最优回文的区间 [bl, br)

        // 构建所有可能的奇数长度回文子串
        for i in 0..n {
            let (l, r) = Self::check(&b, i, i);
            if r - l > best {
                best = r - l;
                bl = l;
                br = r;
            }
        }
        // 构建所有可能的偶数长度回文子串（仅当相邻两字符相等）
        for i in 0..n - 1 {
            if b[i as usize] == b[i as usize + 1] {
                let (l, r) = Self::check(&b, i, i + 1);
                if r - l > best {
                    best = r - l;
                    bl = l;
                    br = r;
                }
            }
        }
        if best < 0 {
            return String::new();
        }
        // 返回最长的回文子串
        String::from_utf8(b[bl as usize..br as usize].to_vec()).unwrap()
    }
}
