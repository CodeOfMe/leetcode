// 530. Minimum Absolute Difference in BST
const MAXI: i32 = i32::MAX;
const MINI: i32 = i32::MIN;

impl Solution {
    // 忠实移植 Python：dfs 返回子树 (最小值, 最大值)，空树返回 (+inf, -inf)，res 记录最小差。
    // 空子树哨兵参与差值时用 i64 防溢出。
    fn dfs(node: &Option<Box<TreeNode>>, res: &mut i64) -> (i32, i32) {
        match node {
            None => (MAXI, MINI),
            Some(nd) => {
                let (l_mn, l_mx) = Self::dfs(&nd.left, res);
                let (r_mn, r_mx) = Self::dfs(&nd.right, res);
                let a = nd.val as i64 - l_mx as i64;
                let b = r_mn as i64 - nd.val as i64;
                if a < *res { *res = a; }
                if b < *res { *res = b; }
                (nd.val.min(l_mn), nd.val.max(r_mx))
            }
        }
    }

    pub fn get_minimum_difference(root: Option<Box<TreeNode>>) -> i32 {
        let mut res: i64 = MAXI as i64;
        Self::dfs(&root, &mut res);
        res as i32
    }
}
