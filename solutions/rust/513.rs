// 513. Find Bottom Left Tree Value
impl Solution {
    // 逐层 BFS：每层第一个节点的值即该层最左值，最后一层的最左值即答案。
    pub fn find_bottom_left_value(root: Option<Box<TreeNode>>) -> i32 {
        let mut bfs: Vec<&TreeNode> = Vec::new();
        if let Some(node) = &root {
            bfs.push(node);
        }
        let mut left = 0;
        while !bfs.is_empty() {
            left = bfs[0].val; // 当前层最左节点的值
            let mut next: Vec<&TreeNode> = Vec::new();
            for node in &bfs {
                if let Some(l) = &node.left {
                    next.push(l);
                }
                if let Some(r) = &node.right {
                    next.push(r);
                }
            }
            bfs = next;
        }
        left
    }
}
