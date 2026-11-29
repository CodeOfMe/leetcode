// 106. Construct Binary Tree from Inorder and Postorder Traversal
impl Solution {
    // 后序末尾元素为根，在中序里定位 ind，先右子树 [ind+1,hi)，再左子树 [lo,ind)
    fn build(postorder: &Vec<i32>, post_idx: &mut i64,
             inorder: &Vec<i32>, lo: usize, hi: usize) -> Option<Box<TreeNode>> {
        if lo >= hi {
            return None;
        }
        let val = postorder[*post_idx as usize];
        *post_idx -= 1;
        let mut ind = lo;
        while inorder[ind] != val {
            ind += 1;
        }
        let mut root = Box::new(TreeNode { val, left: None, right: None });
        root.right = Self::build(postorder, post_idx, inorder, ind + 1, hi);
        root.left = Self::build(postorder, post_idx, inorder, lo, ind);
        Some(root)
    }

    pub fn build_tree(inorder: Vec<i32>, postorder: Vec<i32>) -> Option<Box<TreeNode>> {
        let mut post_idx = postorder.len() as i64 - 1;
        Self::build(&postorder, &mut post_idx, &inorder, 0, inorder.len())
    }
}
