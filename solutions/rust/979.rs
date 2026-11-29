// 979. Distribute Coins in Binary Tree
impl Solution {
    // DFS 返回当前子树需要向外送出（或需要补足）的硬币数
    fn dfs(node: &Option<Box<TreeNode>>, ans: &mut i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let l = Self::dfs(&n.left, ans);
                let r = Self::dfs(&n.right, ans);
                *ans += l.abs() + r.abs();
                n.val + l + r - 1
            }
        }
    }

    pub fn distribute_coins(root: Option<Box<TreeNode>>) -> i32 {
        let mut ans = 0;
        Self::dfs(&root, &mut ans);
        ans
    }
}
