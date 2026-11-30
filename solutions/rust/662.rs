// 662. Maximum Width of Binary Tree
impl Solution {
    // 广度优先逐层遍历，按堆下标给节点编号（左=2*i-1，右=2*i）。
    // 每层宽度 = 最右编号 - 最左编号 + 1，取最大。
    pub fn width_of_binary_tree(root: Option<Box<TreeNode>>) -> i32 {
        let mut cur: Vec<(&TreeNode, i64)> = Vec::new();
        if let Some(r) = &root {
            cur.push((&**r, 1));
        }
        let mut res: i64 = 0;
        while !cur.is_empty() {
            let mn = cur[0].1;
            let mx = cur[cur.len() - 1].1;
            if mx - mn + 1 > res {
                res = mx - mn + 1;
            }
            let mut next: Vec<(&TreeNode, i64)> = Vec::new();
            for (node, pos) in &cur {
                if let Some(l) = &node.left {
                    next.push((l, pos * 2 - 1));
                }
                if let Some(r) = &node.right {
                    next.push((r, pos * 2));
                }
            }
            cur = next;
        }
        res as i32
    }
}
