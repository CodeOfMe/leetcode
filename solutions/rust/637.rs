// 637. 二叉树的层平均值
impl Solution {
    // 广度优先逐层遍历，记录每层平均值
    pub fn average_of_levels(root: Option<Box<TreeNode>>) -> Vec<f64> {
        let mut avg: Vec<f64> = Vec::new();
        let mut q: Vec<&TreeNode> = Vec::new();
        if let Some(node) = &root {
            q.push(node);
        }
        while !q.is_empty() {
            let mut sm: i64 = 0;
            for n in &q {
                sm += n.val as i64;
            }
            avg.push(sm as f64 / q.len() as f64);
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
        avg
    }
}
