// 28. Implement strStr()
impl Solution {
    pub fn str_str(haystack: String, needle: String) -> i32 {
        // 把 haystack 视作 Vec<u8>，查找 needle 连续出现的起始字节索引
        let h = haystack.as_bytes();
        let n = needle.as_bytes();
        let (lh, ln) = (h.len(), n.len());
        // 空 needle 视为在 0 处匹配（与 Python find 行为一致）
        if ln == 0 {
            return 0;
        }
        if ln > lh {
            return -1;
        }
        let mut i = 0usize;
        while i + ln <= lh {
            if &h[i..i + ln] == n {
                return i as i32;
            }
            i += 1;
        }
        -1
    }
}
