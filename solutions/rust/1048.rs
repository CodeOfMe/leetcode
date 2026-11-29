// 1048. Longest String Chain
use std::collections::HashMap;

impl Solution {
    // a 是否为 b 的前驱：b 删除某个字符后等于 a
    fn is_pred(a: &str, b: &str) -> bool {
        if a.len() + 1 != b.len() {
            return false;
        }
        let (mut i, mut j, mut diff) = (0usize, 0usize, 0);
        let ab = a.as_bytes();
        let bb = b.as_bytes();
        while i < ab.len() && j < bb.len() {
            if ab[i] == bb[j] {
                i += 1;
                j += 1;
            } else {
                diff += 1;
                if diff > 1 {
                    return false;
                }
                j += 1;
            }
        }
        true
    }

    // 前驱图 + DFS + memo，memo 按索引缓存
    fn dfs(i: usize, words: &Vec<String>, succ: &Vec<Vec<usize>>, memo: &mut Vec<i32>) -> i32 {
        if memo[i] != 0 {
            return memo[i];
        }
        let mut best = 1;
        for &v in &succ[i] {
            best = best.max(1 + Self::dfs(v, words, succ, memo));
        }
        memo[i] = best;
        best
    }

    pub fn longest_str_chain(mut words: Vec<String>) -> i32 {
        // 按长度排序，方便后继判定（前驱图仍按下标建立，结果与顺序无关）
        words.sort_by_key(|w| w.len());
        let n = words.len();
        let mut succ: Vec<Vec<usize>> = vec![Vec::new(); n];
        for i in 0..n {
            for j in 0..n {
                if Self::is_pred(&words[i], &words[j]) {
                    succ[i].push(j);
                }
            }
        }
        let mut memo = vec![0i32; n];
        let mut ans = 0;
        for i in 0..n {
            ans = ans.max(Self::dfs(i, &words, &succ, &mut memo));
        }
        ans
    }
}
