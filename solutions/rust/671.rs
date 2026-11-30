// 671. Second Minimum Node In a Binary Tree
impl Solution {
    // 深度优先搜索，更新严格大于根值的第二小值
    fn dfs(node: &Option<Box<TreeNode>>, root_val: i32, sec: &mut i32) {
        if let Some(n) = node {
            Self::dfs(&n.left, root_val, sec);
            Self::dfs(&n.right, root_val, sec);
            if root_val < n.val && n.val < *sec {
                *sec = n.val;
            }
        }
    }

    pub fn find_second_minimum_value(root: Option<Box<TreeNode>>) -> i32 {
        let mut sec = i32::MAX;
        if let Some(n) = &root {
            let root_val = n.val;
            Self::dfs(&root, root_val, &mut sec);
        }
        if sec < i32::MAX {
            sec
        } else {
            -1
        }
    }
}
