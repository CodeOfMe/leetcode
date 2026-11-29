// 1145. Binary Tree Coloring Game
impl Solution {
    // 递归统计每个子树节点数，找到值为 x 的节点记录其左右子树大小 (c.0, c.1)
    fn count(node: &Option<Box<TreeNode>>, x: i32, c: &mut (i32, i32)) -> i32 {
        match node {
            None => 0,
            Some(nd) => {
                let l = Self::count(&nd.left, x, c);
                let r = Self::count(&nd.right, x, c);
                if nd.val == x {
                    c.0 = l;
                    c.1 = r;
                }
                l + r + 1
            }
        }
    }

    pub fn btree_game_winning_move(root: Option<Box<TreeNode>>, n: i32, x: i32) -> bool {
        let mut c = (0i32, 0i32); // 目标节点 x 的左右子树节点数
        let total_nodes = Self::count(&root, x, &mut c);
        // 剩余部分（非 x 所在子树）= total - c.0 - c.1 - 1
        let rest = total_nodes - c.0 - c.1 - 1;
        total_nodes / 2 < c.0.max(c.1).max(rest)
    }
}
