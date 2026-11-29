// 617. Merge Two Binary Trees
impl Solution {
    // 合并两棵二叉树，将它们的节点值相加。
    pub fn merge_trees(t1: Option<Box<TreeNode>>, t2: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        match (t1, t2) {
            (Some(a), Some(b)) => {
                // 创建新的根节点，值为两棵树根节点值之和，递归合并左右子树
                Some(Box::new(TreeNode {
                    val: a.val + b.val,
                    left: Self::merge_trees(a.left, b.left),
                    right: Self::merge_trees(a.right, b.right),
                }))
            }
            // 至少一棵为空，返回非空的那棵（都为空则返回 None）
            (Some(a), None) => Some(a),
            (None, Some(b)) => Some(b),
            (None, None) => None,
        }
    }
}
