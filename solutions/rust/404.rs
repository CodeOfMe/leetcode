// 404. Sum of Left Leaves
impl Solution {
    // 递归函数，用于遍历节点并累加左叶子节点值
    fn left(&self, node: &Option<Box<TreeNode>>, sm: &mut i32) {
        if let Some(node) = node {
            // 递归处理左子树
            self.left(&node.left, sm);
            // 检查当前节点的左子节点是否为叶节点
            if let Some(l) = &node.left {
                if l.left.is_none() && l.right.is_none() {
                    *sm += l.val;
                }
            }
            // 递归处理右子树
            self.left(&node.right, sm);
        }
    }

    // 计算二叉树中所有左叶子节点的和
    pub fn sum_of_left_leaves(&self, root: Option<Box<TreeNode>>) -> i32 {
        let mut sm = 0;
        self.left(&root, &mut sm);
        sm
    }
}
