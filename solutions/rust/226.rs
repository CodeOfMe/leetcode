// 226. Invert Binary Tree
impl Solution {
    // 递归交换每个节点的左右子节点
    pub fn invert_tree(root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let mut node = match root {
            Some(n) => n,
            None => return None,
        };
        let l = node.left.take();
        let r = node.right.take();
        node.left = Self::invert_tree(r);
        node.right = Self::invert_tree(l);
        Some(node)
    }
}
