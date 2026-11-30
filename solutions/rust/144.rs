// 144. Binary Tree Preorder Traversal
// 忠实移植 Python 的队列法：res 始终维护成先序顺序，q 为当前层待展开节点。
// 对每个 node，把右孩子插到 res 中 node 之后，再把左孩子插到 node 之后，
// 于是 res 变成 node, left, right 的先序排列；tmp 收集下一层节点。
impl Solution {
    pub fn preorder_traversal(root: Option<Box<TreeNode>>) -> Vec<i32> {
        // 用引用指针数组模拟 Python 里的对象引用（避免生命期问题）
        let root_ptr: Option<&TreeNode> = root.as_deref();
        let mut res: Vec<Option<&TreeNode>> = vec![root_ptr];
        let mut q: Vec<Option<&TreeNode>> = vec![root_ptr];

        let any_non_null = |v: &Vec<Option<&TreeNode>>| v.iter().any(|p| p.is_some());
        let index_of = |v: &Vec<Option<&TreeNode>>, node: Option<&TreeNode>| -> usize {
            v.iter().position(|&p| p == node).unwrap()
        };

        while any_non_null(&q) {
            let mut tmp: Vec<Option<&TreeNode>> = Vec::new();
            for node_opt in q.iter() {
                let node = match node_opt {
                    Some(n) => *n,
                    None => continue,
                };
                if let Some(r) = node.right.as_deref() {
                    let pos = index_of(&res, *node_opt) + 1;
                    res.insert(pos, Some(r));
                    tmp.push(Some(r)); // tmp.append
                }
                if let Some(l) = node.left.as_deref() {
                    let pos = index_of(&res, *node_opt) + 1;
                    res.insert(pos, Some(l));
                    // tmp.insert(-1, left)：插到最后一个元素之前；空则等价于追加
                    if !tmp.is_empty() {
                        let p = tmp.len() - 1;
                        tmp.insert(p, Some(l));
                    } else {
                        tmp.push(Some(l));
                    }
                }
            }
            q = tmp;
        }

        // 过滤掉 None，返回节点值
        res.iter().filter_map(|&p| p.map(|n| n.val)).collect()
    }
}
