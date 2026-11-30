// 968. 监控二叉树 (Binary Tree Cameras)
impl Solution {
    // dfs 返回状态: 0=未覆盖 1=有摄像头 2=已被覆盖
    fn dfs(root: Option<&TreeNode>, res: &mut i32) -> i32 {
        let node = match root {
            None => return 2, // 空节点，状态为可覆盖
            Some(n) => n,
        };
        let left = Self::dfs(node.left.as_deref(), res);
        let right = Self::dfs(node.right.as_deref(), res);

        // 左右子树中有未覆盖的，需要装一个摄像头
        if left == 0 || right == 0 { *res += 1; return 1; }
        // 左右子树至少有一个装了摄像头，当前节点被覆盖
        if left == 1 || right == 1 { return 2; }
        // 否则当前节点未被覆盖
        0
    }

    // 计算覆盖所有节点所需的最少摄像头数量
    pub fn min_camera_cover(root: Option<&TreeNode>) -> i32 {
        let mut res = 0;
        // 根节点自身未被覆盖时需额外增加一个摄像头
        (if Self::dfs(root, &mut res) == 0 { 1 } else { 0 }) + res
    }
}
