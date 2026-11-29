// 1161. Maximum Level Sum of a Binary Tree
impl Solution {
    // 层序遍历，返回层和最大的层号（同和取最小层号）
    pub fn max_level_sum(root: Option<Box<TreeNode>>) -> i32 {
        let mut q: Vec<Option<Box<TreeNode>>> = vec![root];
        let mut best_sum = i32::MIN;
        let mut best_level = 1;
        let mut level = 0;
        while !q.is_empty() {
            let mut s = 0;
            let mut nxt: Vec<Option<Box<TreeNode>>> = Vec::new();
            for node in q.into_iter() {
                if let Some(n) = node {
                    s += n.val;
                    nxt.push(n.left);
                    nxt.push(n.right);
                }
            }
            level += 1;
            if s > best_sum {
                best_sum = s;
                best_level = level;
            }
            // 过滤掉 None，保留与 Python 中 "if child" 一致的行为
            q = nxt.into_iter().filter(|x| x.is_some()).collect();
        }
        best_level
    }
}
