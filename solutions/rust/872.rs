// 872. Leaf-Similar Trees
impl Solution {
    // dfs 收集叶子节点值（按从左到右顺序）
    fn dfs(node: Option<&Box<TreeNode>>, arr: &mut Vec<i32>) {
        if let Some(n) = node {
            if n.left.is_none() && n.right.is_none() {
                arr.push(n.val); // 叶子节点
            }
            Self::dfs(n.left.as_ref(), arr);
            Self::dfs(n.right.as_ref(), arr);
        }
    }

    // 判断两棵树的叶子序列是否相同
    pub fn leaf_similar(root1: Option<Box<TreeNode>>, root2: Option<Box<TreeNode>>) -> bool {
        let mut a1: Vec<i32> = Vec::new();
        let mut a2: Vec<i32> = Vec::new();
        Self::dfs(root1.as_ref(), &mut a1);
        Self::dfs(root2.as_ref(), &mut a2);
        a1 == a2
    }
}
