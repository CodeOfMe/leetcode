// 113. Path Sum II
impl Solution {
    // 先序遍历，residue 为根到父节点的和；命中则把整条路径入结果
    fn traverse(
        node: &Option<Box<TreeNode>>,
        path: &mut Vec<i32>,
        residue: i32,
        target: i32,
        res: &mut Vec<Vec<i32>>,
    ) {
        if let Some(n) = node {
            path.push(n.val);
            if n.left.is_none() && n.right.is_none() && residue + n.val == target {
                res.push(path.clone()); // 命中，整条根到叶路径入结果
            } else {
                Self::traverse(&n.left, path, residue + n.val, target, res);
                Self::traverse(&n.right, path, residue + n.val, target, res);
            }
            path.pop(); // 回溯
        }
    }

    // 查找所有根到叶子且路径和等于 target_sum 的路径
    pub fn path_sum(root: Option<Box<TreeNode>>, target_sum: i32) -> Vec<Vec<i32>> {
        let mut res = Vec::new();
        let mut path = Vec::new();
        Self::traverse(&root, &mut path, 0, target_sum, &mut res);
        res
    }
}
