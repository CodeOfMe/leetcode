// 124. Binary Tree Maximum Path Sum
impl Solution {
    // res 记录全局最大路径和；dfs 返回以当前节点为端点向下的最大单边路径和
    fn dfs(node: Option<&Box<TreeNode>>, res: &mut i32) -> i32 {
        const NEG: i32 = i32::MIN;
        match node {
            None => NEG,
            Some(n) => {
                let l = Self::dfs(n.left.as_ref(), res);
                let r = Self::dfs(n.right.as_ref(), res);
                // 以当前节点为端点的最大单边路径和
                let mut mx = n.val;
                if l != NEG {
                    mx = mx.max(l + n.val);
                }
                if r != NEG {
                    mx = mx.max(r + n.val);
                }
                // 更新全局最大路径和（可含双边）
                let mut both = n.val;
                if l != NEG {
                    both += l;
                }
                if r != NEG {
                    both += r;
                }
                *res = (*res).max(mx).max(both);
                mx
            }
        }
    }

    pub fn max_path_sum(root: Option<Box<TreeNode>>) -> i32 {
        let mut res = i32::MIN;
        Self::dfs(root.as_ref(), &mut res);
        res
    }
}
