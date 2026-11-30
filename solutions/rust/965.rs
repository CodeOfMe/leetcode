// 965. 单值二叉树 (Univalued Binary Tree)
impl Solution {
    // 检查是否为单值二叉树
    pub fn is_unival_tree(root: Option<&TreeNode>) -> bool {
        // 如果根节点为空，返回 true
        let node = match root {
            None => return true,
            Some(n) => n,
        };
        // 检查左、右子节点值是否等于根节点值
        if let Some(l) = &node.left {
            if l.val != node.val { return false; }
        }
        if let Some(r) = &node.right {
            if r.val != node.val { return false; }
        }
        // 递归检查左、右子树
        Self::is_unival_tree(node.left.as_deref()) && Self::is_unival_tree(node.right.as_deref())
    }
}
