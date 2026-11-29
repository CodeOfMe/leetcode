// 1110. Delete Nodes And Return Forest
use std::collections::HashSet;

impl Solution {
    // dfs：返回删除处理后的子树（None 表示本节点被删），同时收集新森林根
    fn dfs(
        node: Option<Box<TreeNode>>,
        deleted: &HashSet<i32>,
        res: &mut Vec<Option<Box<TreeNode>>>,
    ) -> Option<Box<TreeNode>> {
        let mut node = match node {
            Some(n) => n,
            None => return None,
        };
        // 先递归处理左右子树
        node.left = Self::dfs(node.left.take(), deleted, res);
        node.right = Self::dfs(node.right.take(), deleted, res);

        if deleted.contains(&node.val) {
            // 被删：把保留下来的子节点提升为森林根
            if node.left.is_some() {
                res.push(node.left.take());
            }
            if node.right.is_some() {
                res.push(node.right.take());
            }
            None
        } else {
            Some(node)
        }
    }

    pub fn del_nodes(
        root: Option<Box<TreeNode>>,
        to_delete: Vec<i32>,
    ) -> Vec<Option<Box<TreeNode>>> {
        let deleted: HashSet<i32> = to_delete.into_iter().collect();
        let mut res: Vec<Option<Box<TreeNode>>> = Vec::new();
        if let Some(kept) = Self::dfs(root, &deleted, &mut res) {
            res.push(Some(kept));
        }
        res
    }
}
