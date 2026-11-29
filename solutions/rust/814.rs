// 814. Binary Tree Pruning
impl Solution {
    // 后序剪枝：先递归剪左右子树，若当前节点值为 0 且剪完后成了叶子，则删除它
    pub fn prune_tree(root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let mut node = match root {
            Some(n) => n,
            None => return None,
        };
        node.left = Self::prune_tree(node.left.take());
        node.right = Self::prune_tree(node.right.take());
        if node.left.is_none() && node.right.is_none() && node.val == 0 {
            return None;
        }
        Some(node)
    }
}
