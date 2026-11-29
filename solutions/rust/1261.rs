// 1261. Find Elements in a Contaminated Binary Tree
use std::collections::HashSet;

struct FindElements {
    nums: HashSet<i32>, // 还原后的所有节点值
}

impl FindElements {
    // 按 contaminated 规则还原：左子 = 2*real+1，右子 = 2*real+2
    fn dfs(node: &Option<Box<TreeNode>>, real: i32, nums: &mut HashSet<i32>) {
        if let Some(n) = node {
            nums.insert(real);
            Self::dfs(&n.left, real * 2 + 1, nums);
            Self::dfs(&n.right, real * 2 + 2, nums);
        }
    }

    fn new(root: Option<Box<TreeNode>>) -> Self {
        let mut nums = HashSet::new();
        Self::dfs(&root, 0, &mut nums);
        FindElements { nums }
    }

    fn find(&self, target: i32) -> bool {
        self.nums.contains(&target)
    }
}
