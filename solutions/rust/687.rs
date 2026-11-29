// 687. Longest Univalue Path
impl Solution {
    // 返回从 node 出发向下且与 node 值相等的最长单边长度
    fn traverse(node: &Option<Box<TreeNode>>, longest: &mut i32) -> i32 {
        match node {
            None => 0,
            Some(n) => {
                let left_len = Self::traverse(&n.left, longest);
                let right_len = Self::traverse(&n.right, longest);
                let left = match &n.left {
                    Some(l) if l.val == n.val => left_len + 1,
                    _ => 0,
                };
                let right = match &n.right {
                    Some(r) if r.val == n.val => right_len + 1,
                    _ => 0,
                };
                *longest = std::cmp::max(*longest, left + right);
                std::cmp::max(left, right)
            }
        }
    }

    pub fn longest_univalue_path(root: Option<Box<TreeNode>>) -> i32 {
        let mut longest = 0;
        Self::traverse(&root, &mut longest);
        longest
    }
}
