// 756. Pyramid Transition Matrix
use std::collections::HashSet;

impl Solution {
    // 忠实还原 Python 的 DFS：r 是当前行，q 是正在构建的下一行，i 是当前索引。
    fn dfs(r: &str, q: &str, i: usize, allowed: &HashSet<String>) -> bool {
        let lenr = r.len();
        if lenr == 1 {
            return true; // 当前行长度为 1，金字塔构建成功
        }
        for c in "ABCDEFG".chars() {
            // 组合 r[i:i+2] + c（r[i:i+2] 越界时取剩余字符）
            let end = (i + 2).min(lenr);
            let combo = format!("{}{}", &r[i..end], c);
            if allowed.contains(&combo) {
                let qc = format!("{}{}", q, c);
                let mut branch = false;
                if i == lenr - 2 {
                    // 最后一对：尝试用下一行 q+c 递归
                    if Self::dfs(&qc, "", 0, allowed) { branch = true; }
                }
                if !branch && Self::dfs(r, &qc, i + 1, allowed) { branch = true; } // 否则推进 i
                if branch { return true; }
            }
        }
        false
    }

    pub fn pyramid_transition(bottom: String, allowed: Vec<String>) -> bool {
        let set: HashSet<String> = allowed.into_iter().collect();
        Self::dfs(&bottom, "", 0, &set)
    }
}
