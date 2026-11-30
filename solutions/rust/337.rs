// 337. House Robber III
impl Solution {
    // dfs 返回 (不偷当前节点的最大值, 偷当前节点的收益)
    fn dfs(node: &Option<Box<TreeNode>>) -> (i32, i32) {
        match node {
            None => (0, 0), // 空节点返回两个 0
            Some(n) => {
                let l = Self::dfs(&n.left);  // 递归处理左子树
                let r = Self::dfs(&n.right); // 递归处理右子树

                let no_steal = l.0.max(l.1) + r.0.max(r.1); // 不偷当前节点
                let steal = n.val + l.0 + r.0;              // 偷当前节点
                (no_steal, steal)
            }
        }
    }

    // 给定一棵二叉树，实现打家劫舍：不能同时偷两个相邻节点。
    pub fn rob(root: Option<Box<TreeNode>>) -> i32 {
        let (no_steal, steal) = Self::dfs(&root);
        no_steal.max(steal)
    }
}
