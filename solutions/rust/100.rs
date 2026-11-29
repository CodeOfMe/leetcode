// 100. Same Tree
impl Solution {
    // 递归比较两棵树的每个节点
    pub fn is_same_tree(p: Option<Box<TreeNode>>, q: Option<Box<TreeNode>>) -> bool {
        match (p, q) {
            (None, None) => true,
            (Some(a), Some(b)) => {
                a.val == b.val
                    && Self::is_same_tree(a.left, b.left)
                    && Self::is_same_tree(a.right, b.right)
            }
            _ => false,
        }
    }
}
