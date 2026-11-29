// 1239. Maximum Length of a Concatenation of String with Unique Characters
impl Solution {
    // 把字符串编码成 26 位掩码；若自身含重复字符返回 None（对应 Python 的 filter）
    fn to_mask(s: &str) -> Option<(u32, usize)> {
        let mut mask: u32 = 0;
        let mut len = 0usize;
        for &c in s.as_bytes() {
            let bit = 1u32 << (c - b'a');
            if mask & bit != 0 {
                return None;
            }
            mask |= bit;
            len += 1;
        }
        Some((mask, len))
    }

    pub fn max_length(arr: Vec<String>) -> i32 {
        // 初始化队列，包含空字符串（用 (掩码, 长度) 表示）
        let mut bfs: Vec<(u32, usize)> = vec![(0, 0)];

        for b in &arr {
            let (bmask, blen) = match Self::to_mask(b) {
                Some(x) => x,
                None => continue, // 过滤掉含重复字符的字符串
            };
            // bfs += [a + b for a in bfs if not set(a) & set(b)]
            let cur = bfs.len();
            for j in 0..cur {
                if bfs[j].0 & bmask != 0 { continue; } // 字符集合有交集则不能拼接
                bfs.push((bfs[j].0 | bmask, bfs[j].1 + blen));
            }
        }

        // 返回最长字符串的长度
        bfs.iter().map(|p| p.1).max().unwrap() as i32
    }
}
