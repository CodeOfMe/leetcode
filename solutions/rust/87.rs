// 87. Scramble String
// 判断字符串 s1 和 s2 是否为扰动（搅乱）字符串
impl Solution {
    pub fn is_scramble(s1: String, s2: String) -> bool {
        if s1.len() != s2.len() {
            return false;
        }
        Self::scramble(s1.as_bytes(), s2.as_bytes())
    }

    fn scramble(s1: &[u8], s2: &[u8]) -> bool {
        let n = s1.len();
        if n == 0 {
            return true;
        }
        if n == 1 {
            return s1[0] == s2[0];
        }
        if s1 == s2 {
            return true;
        }

        // 字符频次相同（等价于排序后相等），否则不可能是扰动串
        let mut cnt = [0i32; 256];
        for i in 0..n {
            cnt[s1[i] as usize] += 1;
            cnt[s2[i] as usize] -= 1;
        }
        if cnt.iter().any(&|&c| c != 0) {
            return false;
        }

        for i in 1..n {
            // 不交换：s1 前 i 对 s2 前 i，后段对后段
            if Self::scramble(&s1[..i], &s2[..i])
                && Self::scramble(&s1[i..], &s2[i..])
            {
                return true;
            }
            // 交换：s1 前 i 对 s2 后 i，s1 后段对 s2 前段
            if Self::scramble(&s1[..i], &s2[n - i..])
                && Self::scramble(&s1[i..], &s2[..n - i])
            {
                return true;
            }
        }
        false
    }
}
