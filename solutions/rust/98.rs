// 98. Validate Binary Search Tree
impl Solution {
    // 验证节点值是否落在 [mn, mx] 闭区间内，并递归验证左右子树
    fn validate(node: &Option<Box<TreeNode>>, mn: i64, mx: i64) -> bool {
        match node {
            None => true,
            Some(n) => {
                let v = n.val as i64;
                if v < mn || v > mx {
                    return false;
                }
                Self::validate(&n.left, mn, v - 1) && Self::validate(&n.right, v + 1, mx)
            }
        }
    }

    // 检查二叉树是否为有效二叉搜索树（用 i64 边界模拟 ±inf，避免 INT_MIN/INT_MAX 节点值误判）
    pub fn is_valid_bst(root: Option<Box<TreeNode>>) -> bool {
        Self::validate(&root, -4294967296i64, 4294967296i64)
    }
}
