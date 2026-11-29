// 104. Maximum Depth of Binary Tree
impl Solution {
    fn depth(root: &Option<Box<TreeNode>>, d: i32) -> i32 {
        match root {
            None => d,
            Some(node) => {
                std::cmp::max(Self::depth(&node.left, d + 1), Self::depth(&node.right, d + 1))
            }
        }
    }

    pub fn max_depth(root: Option<Box<TreeNode>>) -> i32 {
        Self::depth(&root, 0)
    }
}
