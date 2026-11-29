// 105. Construct Binary Tree from Preorder and Inorder Traversal
impl Solution {
    // 先序首元素为根，在中序里定位 ind，左子树 [lo,ind)，右子树 [ind+1,hi)
    fn build(preorder: &Vec<i32>, pre_idx: &mut usize,
             inorder: &Vec<i32>, lo: usize, hi: usize) -> Option<Box<TreeNode>> {
        if lo >= hi {
            return None;
        }
        let val = preorder[*pre_idx];
        *pre_idx += 1;
        let mut ind = lo;
        while inorder[ind] != val {
            ind += 1;
        }
        let mut root = Box::new(TreeNode { val, left: None, right: None });
        root.left = Self::build(preorder, pre_idx, inorder, lo, ind);
        root.right = Self::build(preorder, pre_idx, inorder, ind + 1, hi);
        Some(root)
    }

    pub fn build_tree(preorder: Vec<i32>, inorder: Vec<i32>) -> Option<Box<TreeNode>> {
        let mut pre_idx = 0usize;
        Self::build(&preorder, &mut pre_idx, &inorder, 0, inorder.len())
    }
}
