// 1026. Maximum Difference Between Node and Ancestor
impl Solution {
    // 返回以 node 为根子树的 (最小值, 最大值)，沿途用祖先差更新 res
    fn dfs(node: &Box<TreeNode>, res: &mut i32) -> (i32, i32) {
        let (mut mx, mut mn) = (node.val, node.val);

        if let Some(l) = &node.left {
            let (l_mn, l_mx) = Self::dfs(l, res);
            mx = mx.max(l_mx);
            mn = mn.min(l_mn);
            *res = (*res).max((l_mn - node.val).abs()).max((l_mx - node.val).abs());
        }

        if let Some(r) = &node.right {
            let (r_mn, r_mx) = Self::dfs(r, res);
            mx = mx.max(r_mx);
            mn = mn.min(r_mn);
            *res = (*res).max((r_mn - node.val).abs()).max((r_mx - node.val).abs());
        }

        (mn, mx)
    }

    // 计算二叉树中任意两个节点值之间的最大差值，其中较大节点是较小节点的祖先
    pub fn max_ancestor_diff(root: Option<Box<TreeNode>>) -> i32 {
        let mut res = 0;
        if let Some(root) = root {
            Self::dfs(&root, &mut res);
        }
        res
    }
}
