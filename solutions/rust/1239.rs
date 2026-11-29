// 1239. Maximum Length of a Concatenation of String with Unique Characters
impl Solution {
    // 把字符串编码成 26 位掩码；若自身含重复字符则返回 -1（对应 Python 的 filter）
    fn to_mask(s: &str) -> (i32, i32) {
        let mut mask = 0i32;
        let mut len = 0i32;
        for c in s.chars() {
            let bit = 1 << (c as u8 - b'a');
            if mask & bit != 0 {
                return (-1, 0);
            }
            mask |= bit;
            len += 1;
        }
        (mask, len)
    }

    pub fn max_length(arr: Vec<String>) -> i32 {
        // BFS 队列，元素为 (掩码, 长度)，初始含空串
        let mut bfs: Vec<(i32, i32)> = vec![(0, 0)];

        for b in &arr {
            let (bmask, blen) = Self::to_mask(b);
            if bmask < 0 {
                continue; // 过滤掉含重复字符的字符串
            }
            // bfs += [a + b for a in bfs if not set(a) & set(b)]
            let cur = bfs.len();
            for j in 0..cur {
                if bfs[j].0 & bmask != 0 {
                    continue; // 有交集则不能拼接
                }
                bfs.push((bfs[j].0 | bmask, bfs[j].1 + blen));
            }
        }

        bfs.iter().map(|p| p.1).max().unwrap()
    }
}
