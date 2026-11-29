// 501. Mode in Binary Search Tree
use std::collections::HashMap;

impl Solution {
    // 先序遍历统计频次（保持首次出现顺序），再取频次等于最大频次的所有值。
    fn traverse(node: &Option<Box<TreeNode>>, keys: &mut Vec<i32>, freq: &mut HashMap<i32, i32>) {
        if let Some(n) = node {
            if !freq.contains_key(&n.val) {
                keys.push(n.val);
            }
            *freq.entry(n.val).or_insert(0) += 1;
            Self::traverse(&n.left, keys, freq);
            Self::traverse(&n.right, keys, freq);
        }
    }

    pub fn find_mode(root: Option<Box<TreeNode>>) -> Vec<i32> {
        let mut keys: Vec<i32> = Vec::new();
        let mut freq: HashMap<i32, i32> = HashMap::new();
        Self::traverse(&root, &mut keys, &mut freq);
        let mut mx = 0;
        for &v in freq.values() {
            if v > mx {
                mx = v;
            }
        }
        keys.into_iter().filter(|&k| freq[&k] == mx).collect()
    }
}
