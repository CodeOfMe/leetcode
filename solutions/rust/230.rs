// 230. Kth Smallest Element in a BST
impl Solution {
    // 中序遍历（左-根-右），计数器计到第 k 个时记录结果
    fn dfs(node: Option<Box<TreeNode>>, k: i32, cnt: &mut i32, res: &mut i32) {
        let mut node = match node {
            Some(n) => n,
            None => return,
        };
        let l = node.left.take();
        if *cnt < k && l.is_some() {
            Self::dfs(l, k, cnt, res);
        }
        *cnt += 1;
        if *cnt == k {
            *res = node.val;
        }
        let r = node.right.take();
        if *cnt < k && r.is_some() {
            Self::dfs(r, k, cnt, res);
        }
    }

    pub fn kth_smallest(root: Option<Box<TreeNode>>, k: i32) -> i32 {
        let mut cnt = 0;
        let mut res = 0;
        Self::dfs(root, k, &mut cnt, &mut res);
        res
    }
}
