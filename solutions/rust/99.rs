// 99. Recover Binary Search Tree
impl Solution {
    // 中序遍历，收集节点引用（按中序顺序），用于定位被交换的两个节点
    fn inorder(node: &Option<Box<TreeNode>>, out: &mut Vec<*mut TreeNode>) {
        if let Some(n) = node {
            Self::inorder(&n.left, out);
            out.push(n.as_ref() as *const TreeNode as *mut TreeNode);
            Self::inorder(&n.right, out);
        }
    }

    // 修复 BST 中被交换的两个节点（中序遍历找逆序对，原地交换值恢复正确排序）
    pub fn recover_tree(root: &mut Option<Box<TreeNode>>) {
        let mut nodes: Vec<*mut TreeNode> = Vec::new();
        Self::inorder(root, &mut nodes);

        let mut swap1: *mut TreeNode = std::ptr::null_mut();
        let mut swap2: *mut TreeNode = std::ptr::null_mut();
        let mut prev: *mut TreeNode = std::ptr::null_mut();

        for &cur in &nodes {
            // 中序序列里出现逆序对：前一个节点值大于当前节点值
            unsafe {
                if !prev.is_null() && (*prev).val > (*cur).val {
                    if swap1.is_null() {
                        swap1 = prev; // 第一个错误节点取首个逆序对前者
                    }
                    swap2 = cur; // 第二个错误节点取最后逆序对后者
                }
            }
            prev = cur;
        }

        if !swap1.is_null() {
            unsafe {
                std::ptr::swap(&mut (*swap1).val, &mut (*swap2).val);
            }
        }
    }
}
