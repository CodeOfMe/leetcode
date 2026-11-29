// 112. Path Sum
impl Solution {
    // 是否存在根到叶子的路径，其节点值之和等于 target_sum
    pub fn has_path_sum(root: Option<Box<TreeNode>>, target_sum: i32) -> bool {
        match root {
            None => false, // 根为空返回 false
            Some(node) => {
                let residue = target_sum - node.val; // 减去当前节点值
                // 到达叶子且剩余为 0，找到符合条件路径
                if node.left.is_none() && node.right.is_none() && residue == 0 {
                    return true;
                }
                Self::has_path_sum(node.left, residue) || Self::has_path_sum(node.right, residue)
            }
        }
    }
}
