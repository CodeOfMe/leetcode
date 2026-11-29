// 129. Sum Root to Leaf Numbers
impl Solution {
    // DFS 累加路径数值：每下一层 cur*10+node.val，叶子处返回子树和
    fn traverse(node: &Option<Box<TreeNode>>, cur: i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let cur = cur * 10 + n.val;
                if n.left.is_none() && n.right.is_none() {
                    return cur; // 叶子：路径数值即贡献
                }
                Self::traverse(&n.left, cur) + Self::traverse(&n.right, cur)
            }
        }
    }

    // 计算根到各叶子所组成数字之和
    pub fn sum_numbers(root: Option<Box<TreeNode>>) -> i32 {
        Self::traverse(&root, 0)
    }
}
