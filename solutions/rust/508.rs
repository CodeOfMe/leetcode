// 508. Find Most Frequent Subtree Sum
use std::collections::HashMap;

impl Solution {
    // 后序遍历计算每个子树和，写入 dic 统计频率，返回频率最高的所有子树和
    fn traverse(node: &Option<Box<TreeNode>>, dic: &mut HashMap<i32, i32>) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let sm = Self::traverse(&n.left, dic) + Self::traverse(&n.right, dic) + n.val;
                *dic.entry(sm).or_insert(0) += 1;
                sm
            }
        }
    }

    pub fn find_frequent_tree_sum(root: Option<Box<TreeNode>>) -> Vec<i32> {
        if root.is_none() {
            return vec![];
        }
        let mut dic: HashMap<i32, i32> = HashMap::new();
        Self::traverse(&root, &mut dic);
        let mx = *dic.values().max().unwrap();
        dic.iter()
            .filter(|(_, v)| **v == mx)
            .map(|(k, _)| *k)
            .collect()
    }
}
