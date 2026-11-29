// 623. Add One Row to Tree
impl Solution {
    // 在深度 d 处插入一行值为 v 的节点（等价于按层遍历到父层再插入）
    fn insert_at(node: &mut Option<Box<TreeNode>>, v: i32, d: i32, depth: i32) {
        if let Some(n) = node.as_mut() {
            if depth == d - 1 {
                // 当前节点是父节点：创建新节点并连接到原树
                let old_left = n.left.take();
                let old_right = n.right.take();
                n.left = Some(Box::new(TreeNode { val: v, left: old_left, right: None }));
                n.right = Some(Box::new(TreeNode { val: v, left: None, right: old_right }));
            } else {
                // 继续向下遍历至目标插入行的父节点所在的层级
                Self::insert_at(&mut n.left, v, d, depth + 1);
                Self::insert_at(&mut n.right, v, d, depth + 1);
            }
        }
    }

    pub fn add_one_row(root: Option<Box<TreeNode>>, v: i32, d: i32) -> Option<Box<TreeNode>> {
        // 当插入行为根节点所在的行时，创建新根节点并连接原树
        if d == 1 {
            return Some(Box::new(TreeNode { val: v, left: root, right: None }));
        }
        let mut root = root;
        Self::insert_at(&mut root, v, d, 1);
        root
    }
}
