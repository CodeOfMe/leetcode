// 951. Flip Equivalent Binary Trees
// 检查时注入的 TreeNode 用 Option<Box<..>>，这里用 Box 递归
impl Solution {
    pub fn flip_equiv(
        root1: Option<Box<TreeNode>>,
        root2: Option<Box<TreeNode>>,
    ) -> bool {
        // 其中一个为空时，两者同时为空才等价
        if root1.is_none() || root2.is_none() {
            return root1.is_none() && root2.is_none();
        }
        let mut r1 = root1.unwrap();
        let mut r2 = root2.unwrap();
        // 左子节点不匹配（值不同或一方缺失）时翻转 root1 的左右子树
        let mismatch = match (&r1.left, &r2.left) {
            (Some(x), Some(y)) => x.val != y.val,
            (None, Some(_)) | (Some(_), None) => true,
            (None, None) => false,
        };
        if mismatch {
            let tmp = r1.left.take();
            r1.left = r1.right.take();
            r1.right = tmp;
        }
        r1.val == r2.val
            && Self::flip_equiv(r1.left.take(), r2.left.take())
            && Self::flip_equiv(r1.right.take(), r2.right.take())
    }
}
