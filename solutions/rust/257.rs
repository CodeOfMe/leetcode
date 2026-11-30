// 257. Binary Tree Paths
impl Solution {
    // 深度优先搜索，遇到叶子节点就记录一条 "a->b->c" 形式的路径
    fn dfs(node: &TreeNode, path: String, res: &mut Vec<String>) {
        if node.left.is_none() && node.right.is_none() {
            res.push(path);
            return;
        }
        if let Some(left) = &node.left {
            Self::dfs(left, format!("{}->{}", path, left.val), res);
        }
        if let Some(right) = &node.right {
            Self::dfs(right, format!("{}->{}", path, right.val), res);
        }
    }

    pub fn binary_tree_paths(root: Option<Box<TreeNode>>) -> Vec<String> {
        let mut res: Vec<String> = Vec::new();
        // 如果根节点为空，直接返回空列表
        if let Some(node) = root {
            Self::dfs(&node, node.val.to_string(), &mut res);
        }
        res
    }
}
