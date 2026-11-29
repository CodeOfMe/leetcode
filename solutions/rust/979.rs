// 979. Distribute Coins in Binary Tree
// dfs 返回当前子树的硬币盈余（或亏缺），沿途累加 |左| + |右| 即为移动次数
impl Solution {
    fn dfs(node: Option<&Box<TreeNode>>, ans: &mut i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let l = Self::dfs(n.left.as_ref(), ans);
                let r = Self::dfs(n.right.as_ref(), ans);
                *ans += l.abs() + r.abs();
                n.val + l + r - 1
            }
        }
    }

    pub fn distribute_coins(root: Option<Box<TreeNode>>) -> i32 {
        let mut ans = 0;
        Self::dfs(root.as_ref(), &mut ans);
        ans
    }
}
