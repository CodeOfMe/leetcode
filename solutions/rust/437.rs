// 437. Path Sum III
// 寻找二叉树中和为 target 的路径数量。
// dic[node] 保存以该节点结尾的所有路径和，递归时把父节点的路径和列表传下来。
impl Solution {
    pub fn path_sum(root: Option<Box<TreeNode>>, target_sum: i32) -> i32 {
        let mut res = 0;
        Self::traverse(root.as_deref(), &[], target_sum, &mut res);
        res
    }

    fn traverse(node: Option<&TreeNode>, parent: &[i32], target: i32, res: &mut i32) {
        if let Some(node) = node {
            let mut cur: Vec<i32> = Vec::with_capacity(parent.len() + 1);
            cur.push(node.val);
            if node.val == target {
                *res += 1;
            }
            for &p in parent {
                let v = p + node.val;
                cur.push(v);
                if v == target {
                    *res += 1;
                }
            }
            Self::traverse(node.left.as_deref(), &cur, target, res);
            Self::traverse(node.right.as_deref(), &cur, target, res);
        }
    }
}
