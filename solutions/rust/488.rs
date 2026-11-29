// 488. Zuma Game
use std::collections::HashMap;

impl Solution {
    // DFS：s 当前字符串状态，c 手头字符计数。返回最少步数，无法完成返回 -1
    fn dfs(s: &str, c: &mut HashMap<u8, i32>) -> i32 {
        if s.is_empty() {
            return 0;
        }
        let bytes = s.as_bytes();
        let mut res = i32::MAX;
        let mut i = 0usize;
        while i < bytes.len() {
            let mut j = i + 1;
            while j < bytes.len() && bytes[i] == bytes[j] {
                j += 1;
            }
            let mut incr = 3 - (j - i) as i32;
            let ch = bytes[i];
            let have = *c.get(&ch).unwrap_or(&0);
            if have >= incr {
                if incr < 0 {
                    incr = 0;
                }
                *c.entry(ch).or_insert(0) -= incr;
                let ns = format!("{}{}", &s[..i], &s[j..]);
                let tep = Self::dfs(&ns, c);
                if tep >= 0 && tep + incr < res {
                    res = tep + incr;
                }
                *c.entry(ch).or_insert(0) += incr;
            }
            i = j;
        }
        if res != i32::MAX { res } else { -1 }
    }

    pub fn find_min_step(board: String, hand: String) -> i32 {
        let mut c: HashMap<u8, i32> = HashMap::new();
        for &b in hand.as_bytes() {
            *c.entry(b).or_insert(0) += 1;
        }
        Self::dfs(&board, &mut c)
    }
}
