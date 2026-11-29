// 1080. Insufficient Nodes in Root to Leaf Paths
impl Solution {
    // 检查并修剪树，使得所有从根到叶的路径上的节点值之和至少为给定的限制。
    pub fn sufficient_subset(root: Option<Box<TreeNode>>, limit: i32) -> Option<Box<TreeNode>> {
        let mut node = match root {
            Some(n) => n,
            None => return None,
        };

        if node.left.is_none() && node.right.is_none() {
            // 叶子节点：若其值不满足剩余限制则删除
            if node.val < limit {
                return None;
            }
            return Some(node);
        }

        // 递归处理左子树，并更新路径和
        let left = Self::sufficient_subset(node.left.take(), limit - node.val);
        node.left = left;
        // 递归处理右子树，并更新路径和
        let right = Self::sufficient_subset(node.right.take(), limit - node.val);
        node.right = right;

        // 若左右子节点都被修剪掉，则该节点可被移除
        if node.left.is_some() || node.right.is_some() {
            Some(node)
        } else {
            None
        }
    }
}
