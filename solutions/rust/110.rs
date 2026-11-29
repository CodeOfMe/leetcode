// 110. Balanced Binary Tree
impl Solution {
    // 计算节点高度，返回 -1 表示子树不平衡
    fn compute_height(node: &Option<Box<TreeNode>>) -> i32 {
        match node {
            None => 0, // 空节点高度为 0
            Some(n) => {
                let left_h = Self::compute_height(&n.left);
                let right_h = Self::compute_height(&n.right);
                // 任一子树不平衡或左右高度差大于 1，返回 -1
                if left_h == -1 || right_h == -1 || (left_h - right_h).abs() > 1 {
                    return -1;
                }
                left_h.max(right_h) + 1
            }
        }
    }

    // 高度结果不为 -1 即平衡
    pub fn is_balanced(root: Option<Box<TreeNode>>) -> bool {
        Self::compute_height(&root) != -1
    }
}
