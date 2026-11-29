// 701. Insert into a Binary Search Tree
impl Solution {
    // 递归下探到空位再创建新节点，原树返回根
    pub fn insert_into_bst(root: Option<Box<TreeNode>>, val: i32) -> Option<Box<TreeNode>> {
        match root {
            None => Some(Box::new(TreeNode { val, left: None, right: None })),
            Some(mut n) => {
                if n.val > val {
                    n.left = Self::insert_into_bst(n.left.take(), val);
                } else if n.val < val {
                    n.right = Self::insert_into_bst(n.right.take(), val);
                }
                Some(n)
            }
        }
    }
}
