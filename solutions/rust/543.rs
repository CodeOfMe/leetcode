// 543. Diameter of Binary Tree
impl Solution {
    // 忠实移植 Python：DFS 返回向下的最长路径长度，res 记录左右路径之和的最大值。
    fn traverse(node: &Option<Box<TreeNode>>, res: &mut i32) -> i32 {
        match node {
            None => 0,
            Some(nd) => {
                let left = Self::traverse(&nd.left, res);
                let right = Self::traverse(&nd.right, res);
                if left + right > *res { *res = left + right; }
                1 + left.max(right)
            }
        }
    }

    pub fn diameter_of_binary_tree(root: Option<Box<TreeNode>>) -> i32 {
        let mut res = 0;
        Self::traverse(&root, &mut res);
        res
    }
}
