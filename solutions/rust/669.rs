// 669. Trim a Binary Search Tree
impl Solution {
    // 修剪二叉搜索树，使所有节点的值位于 [low, high] 之间
    pub fn trim_bst(root: Option<Box<TreeNode>>, low: i32, high: i32) -> Option<Box<TreeNode>> {
        let mut node = match root {
            Some(n) => n,
            None => return None,
        };
        // 递归处理左子树和右子树
        let left = node.left.take();
        node.left = Self::trim_bst(left, low, high);
        let right = node.right.take();
        node.right = Self::trim_bst(right, low, high);

        // 如果当前节点值不在 [low, high] 范围内，返回其符合条件的子节点
        if node.val > high || node.val < low {
            if node.left.is_some() {
                node.left
            } else {
                node.right
            }
        } else {
            Some(node)
        }
    }
}
