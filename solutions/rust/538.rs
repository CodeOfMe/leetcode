// 538. Convert BST to Greater Tree
impl Solution {
    // 忠实移植 Python：反序中序遍历（右->根->左），累加和 residue 更新节点值。
    // 由于 LeetCode Rust 用 Box<TreeNode>，需要 &mut 才能修改节点，这里借用 &mut 传递。
    fn traverse(node: &mut Option<Box<TreeNode>>, residue: &mut i32) {
        if let Some(nd) = node {
            Self::traverse(&mut nd.right, residue);
            nd.val += *residue;
            *residue = nd.val;
            Self::traverse(&mut nd.left, residue);
        }
    }

    pub fn convert_bst(mut root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let mut residue: i32 = 0;
        Self::traverse(&mut root, &mut residue);
        root
    }
}
