// 700. Search in a Binary Search Tree
impl Solution {
    // 二叉搜索树查找：目标小往左，大往右，否则返回当前节点
    pub fn search_bst(root: Option<Box<TreeNode>>, val: i32) -> Option<Box<TreeNode>> {
        let mut cur = root;
        loop {
            let mut node = match cur {
                Some(n) => n,
                None => return None,
            };
            if val < node.val {
                cur = node.left.take();
            } else if val > node.val {
                cur = node.right.take();
            } else {
                return Some(node);
            }
        }
    }
}
