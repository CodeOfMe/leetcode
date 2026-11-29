// 3. Longest Substring Without Repeating Characters
impl Solution {
    pub fn length_of_longest_substring(s: String) -> i32 {
        // 滑动窗口：记录每个字符最近一次出现的位置，配合窗口起点 start
        let mut last: std::collections::HashMap<char, i32> = std::collections::HashMap::new();
        let (mut max_len, mut start) = (0, 0); // 最大长度与窗口起点
        for (i, c) in s.chars().enumerate() {
            let i = i as i32;
            // 如果当前字符已出现且上次位置在窗口内，则收缩起点；否则用当前窗口长度刷新最大长度
            match last.get(&c) {
                Some(&p) if p >= start => start = p + 1,
                _ => max_len = max_len.max(i - start + 1),
            }
            last.insert(c, i); // 更新字符出现位置
        }
        max_len
    }
}
