// 107. Binary Tree Level Order Traversal II
impl Solution {
    // 广度优先逐层收集每层节点值，最后逆序返回（从底到顶）
    pub fn level_order_bottom(root: Option<Box<TreeNode>>) -> Vec<Vec<i32>> {
        let mut levels: Vec<Vec<i32>> = Vec::new();
        let mut q: Vec<&TreeNode> = Vec::new();
        if let Some(node) = &root {
            q.push(node);
        }
        while !q.is_empty() {
            let vals: Vec<i32> = q.iter().map(|n| n.val).collect();
            levels.push(vals);
            let mut nq: Vec<&TreeNode> = Vec::new();
            for n in &q {
                if let Some(l) = &n.left {
                    nq.push(l);
                }
                if let Some(r) = &n.right {
                    nq.push(r);
                }
            }
            q = nq;
        }
        levels.reverse();
        levels
    }
}
