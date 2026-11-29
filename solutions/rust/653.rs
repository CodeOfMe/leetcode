// 653. 二叉搜索树中的两数之和
use std::collections::HashSet;

impl Solution {
    // 深度优先遍历，dic 记录已访问节点值；若存在两数之和为 k 返回 true
    fn traverse(node: &Option<Box<TreeNode>>, k: i32, dic: &mut HashSet<i32>) -> bool {
        match node {
            None => false,
            Some(n) => {
                let diff = k - n.val;
                if dic.contains(&diff) {
                    return true;
                }
                dic.insert(n.val);
                Self::traverse(&n.left, k, dic) || Self::traverse(&n.right, k, dic)
            }
        }
    }

    pub fn find_target(root: Option<Box<TreeNode>>, k: i32) -> bool {
        let mut dic: HashSet<i32> = HashSet::new();
        Self::traverse(&root, k, &mut dic)
    }
}
