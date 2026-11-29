// 563. Binary Tree Tilt
impl Solution {
    // 后序遍历：traverse 返回以 node 为根的子树节点值之和，
    // 同时把左右子树和之差的绝对值累加到 tilt
    fn traverse(node: &Option<Box<TreeNode>>, tilt: &mut i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let left = Self::traverse(&n.left, tilt); // 左子树值之和
                let right = Self::traverse(&n.right, tilt); // 右子树值之和
                *tilt += (right - left).abs(); // 累加当前节点倾斜度
                n.val + left + right // 当前子树值之和
            }
        }
    }

    pub fn find_tilt(root: Option<Box<TreeNode>>) -> i32 {
        let mut tilt = 0;
        Self::traverse(&root, &mut tilt);
        tilt // 所有倾斜度之和
    }
}
