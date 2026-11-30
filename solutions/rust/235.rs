// 235. Lowest Common Ancestor of a BST
impl Solution {
    // 取节点值
    fn val(n: &Option<Box<TreeNode>>) -> i32 {
        n.as_ref().unwrap().val
    }

    // 沿路径下移并移交目标子树的所有权（BST 节点值唯一）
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

    // 利用 BST 有序性：两者都小走左，两者都大走右，否则当前节点即分叉点
    pub fn lowest_common_ancestor(
        root: Option<Box<TreeNode>>,
        p: Option<Box<TreeNode>>,
        q: Option<Box<TreeNode>>,
    ) -> Option<Box<TreeNode>> {
        let (pv, qv) = (Self::val(&p), Self::val(&q));
        let mut cur = &root;
        let lca_val = loop {
            let node = cur.as_ref().unwrap();
            if pv < node.val && qv < node.val {
                cur = &node.left;
            } else if pv > node.val && qv > node.val {
                cur = &node.right;
            } else {
                break node.val;
            }
        };
        Self::find(root, lca_val)
    }
}
