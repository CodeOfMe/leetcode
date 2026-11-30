// 222. Count Complete Tree Nodes
impl Solution {
    // 沿左子链获取树的深度
    fn get_depth(root: &Option<Box<TreeNode>>) -> i32 {
        match root {
            None => 0,
            Some(node) => 1 + Self::get_depth(&node.left),
        }
    }

    // 计算节点总数：左右深度相同则左子树为满树，否则右子树为满树
    pub fn count_nodes(root: Option<Box<TreeNode>>) -> i32 {
        match root {
            None => 0,
            Some(node) => {
                let l = Self::get_depth(&node.left);
                let r = Self::get_depth(&node.right);
                if l == r {
                    (1 << l) + Self::count_nodes(node.right)
                } else {
                    (1 << r) + Self::count_nodes(node.left)
                }
            }
        }
    }
}
