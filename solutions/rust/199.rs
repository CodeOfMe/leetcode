// 199. Binary Tree Right Side View
// 右视图：逐层 BFS，每层取最后一个非空节点的值。用引用指针数组模拟 Python 的对象引用。
impl Solution {
    pub fn right_side_view(root: Option<Box<TreeNode>>) -> Vec<i32> {
        let root_ptr: Option<&TreeNode> = root.as_deref();
        let mut q: Vec<Option<&TreeNode>> = vec![root_ptr];
        let mut res: Vec<i32> = Vec::new();

        let any_non_null = |v: &Vec<Option<&TreeNode>>| v.iter().any(|p| p.is_some());

        while any_non_null(&q) {
            // 当前层最右的非空节点
            let last = q.iter().rev().find_map(|p| *p).unwrap();
            res.push(last.val);

            let mut nq: Vec<Option<&TreeNode>> = Vec::new();
            for node_opt in q.iter() {
                if let Some(node) = node_opt {
                    if node.left.is_some() {
                        nq.push(node.left.as_deref());
                    }
                    if node.right.is_some() {
                        nq.push(node.right.as_deref());
                    }
                }
            }
            q = nq;
        }
        res
    }
}
