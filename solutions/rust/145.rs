// 145. 二叉树的后序遍历 (迭代: 反向前序遍历)
impl Solution {
    pub fn postorder_traversal(root: Option<Box<TreeNode>>) -> Vec<i32> {
        let mut ret: Vec<i32> = Vec::new();
        let mut stack: Vec<&TreeNode> = Vec::new();
        if let Some(r) = root.as_deref() {
            stack.push(r);
        }
        while let Some(node) = stack.pop() {
            ret.push(node.val);
            // 先压右子节点再压左子节点, 保证出栈时先处理左子树
            if let Some(right) = node.right.as_deref() {
                stack.push(right);
            }
            if let Some(left) = node.left.as_deref() {
                stack.push(left);
            }
        }
        // 反转列表得到正确的后序遍历结果
        ret.reverse();
        ret
    }
}
