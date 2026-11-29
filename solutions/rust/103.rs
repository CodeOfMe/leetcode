// 103. Binary Tree Zigzag Level Order Traversal
impl Solution {
    // 逐层遍历，偶数层正序、奇数层倒序加入结果
    pub fn zigzag_level_order(root: Option<Box<TreeNode>>) -> Vec<Vec<i32>> {
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut q: Vec<&TreeNode> = Vec::new();
        if let Some(node) = &root {
            q.push(node);
        }
        let mut i = 0usize; // 层号
        while !q.is_empty() {
            let vals: Vec<i32> = if i % 2 == 0 {
                q.iter().map(|n| n.val).collect()
            } else {
                q.iter().rev().map(|n| n.val).collect()
            };
            res.push(vals);
            let mut nq: Vec<&TreeNode> = Vec::new();
            for n in &q {
                if let Some(l) = &n.left {
                    nq.push(l);
                }
                if let Some(r) = &n.right {
                    nq.push(r);
                }
            }
            q = nq;
            i += 1;
        }
        res
    }
}
