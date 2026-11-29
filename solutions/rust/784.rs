// 784. Letter Case Permutation
impl Solution {
    // BFS：bfs 保存当前生成的所有大小写组合，逐字符扩展
    pub fn letter_case_permutation(s: String) -> Vec<String> {
        let mut bfs = vec![String::new()];
        for c in s.chars() {
            let mut next = Vec::new();
            if c.is_ascii_digit() {
                // 数字：直接追加到每个已有组合之后
                for st in &bfs {
                    let mut t = st.clone();
                    t.push(c);
                    next.push(t);
                }
            } else {
                // 字母：生成小写与大写两种可能
                for st in &bfs {
                    let mut t = st.clone();
                    t.extend(c.to_lowercase());
                    next.push(t);
                }
                for st in &bfs {
                    let mut t = st.clone();
                    t.extend(c.to_uppercase());
                    next.push(t);
                }
            }
            bfs = next;
        }
        bfs
    }
}
