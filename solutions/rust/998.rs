// 998. Maximum Binary Tree II
impl Solution {
    // 沿右子树下降：若到达空位或新值更大，则新建节点并把原子树作为其左孩子。
    // 由于始终只沿 right 下降并作为 right 孩子挂回，parent 修正等价于这里
    // 用所有权递归把返回的新节点接回 node.right。
    pub fn insert_into_max_tree(
        root: Option<Box<TreeNode>>,
        val: i32,
    ) -> Option<Box<TreeNode>> {
        match root {
            None => Some(Box::new(TreeNode { val, left: None, right: None })),
            Some(mut node) => {
                if val > node.val {
                    Some(Box::new(TreeNode { val, left: Some(node), right: None }))
                } else {
                    node.right = Self::insert_into_max_tree(node.right, val);
                    Some(node)
                }
            }
        }
    }
}
