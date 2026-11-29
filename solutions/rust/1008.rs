// 1008. Construct Binary Search Tree from Preorder Traversal
impl Solution {
    // 递归 + 上界 重建 BST，结果与 Python 用栈迭代构建的树完全一致。
    // idx 为当前全局消费下标（先序），bound 为当前子树允许的最大值。
    fn build(preorder: &Vec<i32>, idx: &mut usize, bound: i32) -> Option<Box<TreeNode>> {
        if *idx >= preorder.len() || preorder[*idx] > bound {
            return None;
        }
        let v = preorder[*idx];
        *idx += 1;
        let mut node = Box::new(TreeNode { val: v, left: None, right: None });
        node.left = Self::build(preorder, idx, v);
        node.right = Self::build(preorder, idx, bound);
        Some(node)
    }

    pub fn bst_from_preorder(preorder: Vec<i32>) -> Option<Box<TreeNode>> {
        let mut idx = 0usize;
        Self::build(&preorder, &mut idx, i32::MAX)
    }
}
