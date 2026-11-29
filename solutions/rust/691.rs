// 691. Stickers to Spell Word
impl Solution {
    // 带剪枝的 DFS：逐字符处理 target，必要时尝试一张能覆盖当前字符的贴纸
    fn dfs(
        stickers: &Vec<String>,
        target: &Vec<u8>,
        cnt: &Vec<i32>,
        dic: &mut Vec<i32>,
        used: i32,
        i: usize,
        res: &mut i32,
    ) {
        if i == target.len() {
            if used < *res {
                *res = used;
            }
            return;
        }
        let ch = (target[i] - b'a') as usize;
        if dic[ch] >= cnt[ch] {
            Self::dfs(stickers, target, cnt, dic, used, i + 1, res);
        } else if used < *res - 1 {
            for s in stickers {
                if s.as_bytes().contains(&target[i]) {
                    for &c in s.as_bytes() {
                        dic[(c - b'a') as usize] += 1;
                    }
                    Self::dfs(stickers, target, cnt, dic, used + 1, i + 1, res);
                    for &c in s.as_bytes() {
                        dic[(c - b'a') as usize] -= 1;
                    }
                }
            }
        }
    }

    pub fn min_stickers(stickers: Vec<String>, target: String) -> i32 {
        let target_bytes = target.into_bytes();
        let mut cnt = vec![0i32; 26];
        for &c in &target_bytes {
            cnt[(c - b'a') as usize] += 1;
        }
        let mut res = i32::MAX;
        let mut dic = vec![0i32; 26];
        Self::dfs(&stickers, &target_bytes, &cnt, &mut dic, 0, 0, &mut res);
        if res == i32::MAX {
            -1
        } else {
            res
        }
    }
}
