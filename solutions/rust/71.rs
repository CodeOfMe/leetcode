// 71. Simplify Path
impl Solution {
    pub fn simplify_path(path: String) -> String {
        // 按 '/' 切分，用栈处理 '.' 与 '..'
        let mut stack: Vec<&str> = Vec::new();
        for c in path.split('/') {
            if c == ".." {
                stack.pop();
            } else if !c.is_empty() && c != "." {
                stack.push(c);
            }
        }
        let mut res = String::from("/");
        res.push_str(&stack.join("/"));
        res
    }
}
