// 783. Minimum Distance Between BST Nodes
impl Solution {
    // 深度优先搜索：空节点返回 (inf, inf, -inf) 表示不存在差值与边界
    // 返回三元组：子树内最小差值、子树最小值、子树最大值
    fn dfs(node: Option<Box<TreeNode>>) -> (f64, f64, f64) {
        match node {
            None => (f64::INFINITY, f64::INFINITY, f64::NEG_INFINITY),
            Some(mut n) => {
                let (l, l_mn, l_mx) = Self::dfs(n.left.take());
                let (r, r_mn, r_mx) = Self::dfs(n.right.take());

                let val = n.val as f64;
                // 当前节点与左子树最大值的差、与右子树最小值的差，连同左右子树内部最小差
                let best = l.min(val - l_mx).min(r).min(r_mn - val);
                let mn = l_mn.min(val);
                let mx = r_mx.max(val);
                (best, mn, mx)
            }
        }
    }

    // 二叉查找树中任意两节点间的最小差值
    pub fn min_diff_in_bst(root: Option<Box<TreeNode>>) -> f64 {
        Self::dfs(root).0
    }
}
