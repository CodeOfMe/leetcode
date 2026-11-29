// 102. Binary Tree Level Order Traversal
impl Solution {
    // 广度优先逐层遍历：q 为当前层节点，每层收集值后展开成下一层
    pub fn level_order(root: Option<Box<TreeNode>>) -> Vec<Vec<i32>> {
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut q: Vec<&TreeNode> = Vec::new();
        if let Some(node) = &root {
            q.push(node);
        }
        while !q.is_empty() {
            let vals: Vec<i32> = q.iter().map(|n| n.val).collect();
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
        }
        res
    }
}
