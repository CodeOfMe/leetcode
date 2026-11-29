// 1022. Sum of Root To Leaf Binary Numbers
impl Solution {
    // 递归：num=(num<<1)+val 累加路径二进制值；叶子返回该值，内部节点返回左右子之和，逐层 mod 1e9+7。
    fn dfs(r: &Option<Box<TreeNode>>, num: i64) -> i64 {
        match r {
            None => 0,
            Some(node) => {
                let num = (num << 1) + node.val as i64;
                let res = if node.left.is_some() || node.right.is_some() {
                    Self::dfs(&node.left, num) + Self::dfs(&node.right, num)
                } else {
                    num
                };
                res % 1000000007
            }
        }
    }

    pub fn sum_root_to_leaf(root: Option<Box<TreeNode>>) -> i32 {
        Self::dfs(&root, 0) as i32
    }
}
