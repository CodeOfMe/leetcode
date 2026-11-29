// 652. 找到重复的子树
use std::collections::HashMap;

// 为 shim 提供的 TreeNode 补充 Clone，便于按结构重复返回子树根节点
impl Clone for TreeNode {
    fn clone(&self) -> Self {
        TreeNode {
            val: self.val,
            left: self.left.clone(),
            right: self.right.clone(),
        }
    }
}

impl Solution {
    // 把子树序列化为结构字符串，返回出现多次的子树首个根节点
    pub fn find_duplicate_subtrees(
        root: Option<Box<TreeNode>>,
    ) -> Vec<Option<Box<TreeNode>>> {
        let mut counts: HashMap<String, i32> = HashMap::new();
        let mut res: Vec<Option<Box<TreeNode>>> = Vec::new();
        Self::dfs(&root, &mut counts, &mut res);
        res
    }

    fn dfs(
        root: &Option<Box<TreeNode>>,
        counts: &mut HashMap<String, i32>,
        res: &mut Vec<Option<Box<TreeNode>>>,
    ) -> String {
        match root {
            None => "null".to_string(),
            Some(node) => {
                let struct_str = format!(
                    "{},{},{}",
                    node.val,
                    Self::dfs(&node.left, counts, res),
                    Self::dfs(&node.right, counts, res)
                );
                // 当且仅当计数达到 2 时恰好记录一次首个根节点，避免重复
                let cnt = counts.entry(struct_str.clone()).or_insert(0);
                *cnt += 1;
                if *cnt == 2 {
                    res.push(Some(Box::new((**node).clone())));
                }
                struct_str
            }
        }
    }
}
