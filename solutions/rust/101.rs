// 101. Symmetric Tree
impl Solution {
    // 检查两棵子树是否互为镜像
    fn is_mirror(left: &Option<Box<TreeNode>>, right: &Option<Box<TreeNode>>) -> bool {
        match (left, right) {
            (None, None) => true,
            (Some(a), Some(b)) => {
                a.val == b.val
                    && Self::is_mirror(&a.left, &b.right)
                    && Self::is_mirror(&a.right, &b.left)
            }
            _ => false,
        }
    }

    pub fn is_symmetric(root: Option<Box<TreeNode>>) -> bool {
        match root {
            None => true, // 空树是对称的
            Some(node) => Self::is_mirror(&node.left, &node.right),
        }
    }
}
