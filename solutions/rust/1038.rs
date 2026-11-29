// 1038. Binary Search Tree to Greater Sum Tree
impl Solution {
    // 反的中序遍历，用可变引用原地把节点改成累加值
    fn helper(node: Option<&mut Box<TreeNode>>, sum: &mut i32) {
        if let Some(n) = node {
            Self::helper(n.right.as_mut(), sum);
            *sum += n.val;
            n.val = *sum;
            Self::helper(n.left.as_mut(), sum);
        }
    }

    pub fn bst_to_gst(mut root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let mut sum = 0;
        Self::helper(root.as_mut(), &mut sum);
        root
    }
}
