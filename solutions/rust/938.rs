// 938. Range Sum of BST
impl Solution {
    // 借用递归，避免对不可 Clone 的 TreeNode 深拷贝
    fn sum(node: &Option<Box<TreeNode>>, low: i32, high: i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let l = Self::sum(&n.left, low, high);
                let r = Self::sum(&n.right, low, high);
                if low <= n.val && n.val <= high { l + r + n.val }
                else { l + r }
            }
        }
    }

    pub fn range_sum_bst(root: Option<Box<TreeNode>>, low: i32, high: i32) -> i32 {
        // 中序递归：命中范围就累加节点值，否则两边继续
        Self::sum(&root, low, high)
    }
}
