// 515. Find Largest Value in Each Tree Row
impl Solution {
    // 给定二叉树根节点，返回每一层中的最大值。逐层 BFS，每层取节点值的最大值。
    pub fn largest_values(root: Option<Box<TreeNode>>) -> Vec<i32> {
        let mut res: Vec<i32> = Vec::new();
        let mut q: Vec<&TreeNode> = Vec::new();
        if let Some(node) = &root {
            q.push(node);
        }
        while !q.is_empty() {
            let mut mx = q[0].val;
            for node in &q {
                if node.val > mx {
                    mx = node.val;
                }
            }
            res.push(mx); // 当前层最大值
            let mut next: Vec<&TreeNode> = Vec::new();
            for node in &q {
                if let Some(l) = &node.left {
                    next.push(l);
                }
                if let Some(r) = &node.right {
                    next.push(r);
                }
            }
            q = next;
        }
        res
    }
}
