// 22. Generate Parentheses
impl Solution {
    // 逐层展开 (l, r, s)，每步能加左括号(l+1<=n)或右括号(l>r)。忠实还原 Python 的 BFS。
    pub fn generate_parenthesis(n: i32) -> Vec<String> {
        let mut bfs: Vec<(i32, i32, String)> = vec![(0, 0, String::new())];
        for _ in 0..2 * n {
            let mut nxt: Vec<(i32, i32, String)> = Vec::new();
            for (l, r, s) in bfs {
                if l + 1 <= n {
                    nxt.push((l + 1, r, format!("{}(", s)));
                }
                if l - r != 0 {
                    nxt.push((l, r + 1, format!("{})", s)));
                }
            }
            bfs = nxt;
        }
        bfs.into_iter().map(|(_, _, s)| s).collect()
    }
}
