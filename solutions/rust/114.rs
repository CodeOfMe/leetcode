// 114. Flatten Binary Tree to Linked List
impl Solution {
    pub fn flatten(root: &mut Option<Box<TreeNode>>) {
        // 前序就地展开（O(1) 额外空间）：把当前节点的左子树整体插入到
        // 节点与其原右子树之间，然后沿右链下移。
        // 用裸指针穿过 Option<Box<..>> 链，便于在每步 take/move 子树。
        let mut cur = root as *mut Option<Box<TreeNode>>;
        unsafe {
            while let Some(node) = &mut *cur {
                let left = node.left.take();
                if let Some(mut left) = left {
                    // 找到左子树右链的最右节点 pred（借用裸指针，绕过借用检查器）
                    let mut pred: *mut TreeNode = &mut *left;
                    while let Some(r) = &mut (*pred).right {
                        pred = &mut **r;
                    }
                    // pred.right 接上原右子树，node.right 指向左子树
                    (*pred).right = node.right.take();
                    node.right = Some(left);
                }
                cur = &mut node.right;
            }
        }
    }
}
