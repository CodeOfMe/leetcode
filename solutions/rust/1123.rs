// 1123. Lowest Common Ancestor of Deepest Leaves
impl Solution {
    // 返回 (子树深度, 最深叶子的最近公共祖先的节点值)
    fn helper(root: &Option<Box<TreeNode>>) -> (i32, Option<i32>) {
        match root {
            None => (0, None),
            Some(node) => {
                let (d1, lca1) = Self::helper(&node.left);
                let (d2, lca2) = Self::helper(&node.right);

                let node_val = if d1 > d2 {
                    lca1
                } else if d1 < d2 {
                    lca2
                } else {
                    Some(node.val)
                };
                (d1.max(d2) + 1, node_val)
            }
        }
    }

    // 沿路径下移并移交目标子树的所有权（节点值唯一）
    fn find(node: Option<Box<TreeNode>>, target: i32) -> Option<Box<TreeNode>> {
        match node {
            None => None,
            Some(mut n) => {
                if n.val == target {
                    Some(n)
                } else {
                    let l = Self::find(n.left.take(), target);
                    if l.is_some() {
                        l
                    } else {
                        Self::find(n.right.take(), target)
                    }
                }
            }
        }
    }

    pub fn lca_deepest_leaves(root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let (_, lca) = Self::helper(&root);
        match lca {
            Some(v) => Self::find(root, v),
            None => None,
        }
    }
}
