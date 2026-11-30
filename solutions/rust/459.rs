// 459. Repeated Substring Pattern
impl Solution {
    // 判断字符串能否由某个子串重复构成。
    // 遍历候选子串长度 i（从 2 到 len-1），若 len 能被 i 整除则检查 s 是否周期为 i。
    pub fn repeated_substring_pattern(s: String) -> bool {
        let b = s.as_bytes();
        let len = b.len();
        if len <= 1 {
            return false;
        }
        for i in 2..len {
            if len % i != 0 {
                continue;
            }
            let mut ok = true;
            let mut j = i;
            while j < len && ok {
                if b[j] != b[j - i] {
                    ok = false;
                }
                j += 1;
            }
            if ok {
                return true;
            }
        }
        false
    }
}
