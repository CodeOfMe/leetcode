// 424. 替换后的最长重复字符
impl Solution {
    pub fn character_replacement(s: String, k: i32) -> i32 {
        let b = s.as_bytes();
        // 初始化计数数组、起始位置和结束位置
        let mut dic = [0i32; 26];
        let mut start = 0i32;
        let mut end = 0i32;
        for i in 1..=(b.len() as i32) {
            end = i;
            dic[(b[(end - 1) as usize] - b'A') as usize] += 1;
            // 求当前窗口中出现次数最多的字符的计数
            let mx = dic.iter().max().copied().unwrap();
            // 如果当前窗口需要替换的字符数超过 k，则缩小窗口
            if end - start - mx > k {
                dic[(b[start as usize] - b'A') as usize] -= 1;
                start += 1;
            }
        }
        // 结束位置减去起始位置即为最大长度
        end - start
    }
}
