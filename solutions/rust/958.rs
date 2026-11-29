// 958. Check Completeness of a Binary Tree
// 按完全二叉树的堆式下标判定：节点数 count 与最大下标 max，完全 <=> max < count（0 基下标）
impl Solution {
    fn size(node: &Option<Box<TreeNode>>) -> i64 {
        match node {
            None => 0,
            Some(n) => 1 + Self::size(&n.left) + Self::size(&n.right),
        }
    }

    fn max_index(node: &Option<Box<TreeNode>>, idx: i64) -> i64 {
        match node {
            None => -1,
            Some(n) => {
                let mut m = idx;
                let l = Self::max_index(&n.left, 2 * idx + 1);
                let r = Self::max_index(&n.right, 2 * idx + 2);
                if l > m { m = l; }
                if r > m { m = r; }
                m
            }
        }
    }

    pub fn is_complete_tree(root: Option<Box<TreeNode>>) -> bool {
        let count = Self::size(&root);
        let mx = Self::max_index(&root, 0);
        mx < count
    }
}
