// 450. Delete Node in a BST
impl Solution {
    // 二叉搜索树删除：命中后用右子树最小值替换并递归删除该最小节点
    pub fn delete_node(root: Option<Box<TreeNode>>, key: i32) -> Option<Box<TreeNode>> {
        let mut node = match root {
            Some(n) => n,
            None => return None,
        };
        if node.val > key {
            node.left = Self::delete_node(node.left.take(), key); // key 在左子树
        } else if node.val < key {
            node.right = Self::delete_node(node.right.take(), key); // key 在右子树
        } else {
            // 命中待删节点
            match (node.left.take(), node.right.take()) {
                (None, r) => return r,
                (l, None) => return l,
                (left, Some(mut right)) => {
                    // 找右子树最小值替换当前节点值，再删除该最小节点
                    let mut cur: &mut TreeNode = &mut right;
                    let mini = loop {
                        if cur.left.is_some() {
                            cur = cur.left.as_mut().unwrap();
                        } else {
                            break cur.val;
                        }
                    };
                    node.val = mini;
                    node.right = Self::delete_node(Some(right), mini);
                    node.left = left;
                }
            }
        }
        Some(node)
    }
}
