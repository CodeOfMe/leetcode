// 993. Cousins in Binary Tree
impl Solution {
    // DFS 找出目标节点的深度与父节点值（root 的父节点用哨兵 i64 表示）。
    fn dfs(
        node: &Option<Box<TreeNode>>,
        parent_val: i64,
        depth: i32,
        target: i32,
    ) -> Option<(i32, i64)> {
        match node {
            None => None,
            Some(n) => {
                if n.val == target {
                    return Some((depth, parent_val));
                }
                Self::dfs(&n.left, n.val as i64, depth + 1, target)
                    .or_else(|| Self::dfs(&n.right, n.val as i64, depth + 1, target))
            }
        }
    }

    pub fn is_cousins(root: Option<Box<TreeNode>>, x: i32, y: i32) -> bool {
        match (
            Self::dfs(&root, -1i64, 0, x),
            Self::dfs(&root, -1i64, 0, y),
        ) {
            (Some((dx, px)), Some((dy, py))) => dx == dy && px != py,
            _ => false,
        }
    }
}
