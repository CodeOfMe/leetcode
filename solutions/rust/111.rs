// 111. Minimum Depth of Binary Tree
impl Solution {
    // 递归计算节点子树的最小深度
    fn compute(node: &Option<Box<TreeNode>>) -> i32 {
        match node {
            None => 0, // 空节点深度为 0
            Some(n) => {
                let left_d = Self::compute(&n.left);
                let right_d = Self::compute(&n.right);
                if n.left.is_some() && n.right.is_some() {
                    // 左右孩子都不为空时，取较浅的那一个子树深度加 1
                    left_d.min(right_d) + 1
                } else {
                    // 只有一个子节点或没有子节点时，返回非空子树深度加 1
                    left_d.max(right_d) + 1
                }
            }
        }
    }

    // 计算二叉树的最小深度
    pub fn min_depth(root: Option<Box<TreeNode>>) -> i32 {
        Self::compute(&root)
    }
}
