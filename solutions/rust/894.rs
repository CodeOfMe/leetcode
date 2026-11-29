// 894. All Possible Full Binary Trees

fn clone_tree(t: &Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
    match t {
        None => None,
        Some(b) => Some(Box::new(TreeNode {
            val: b.val,
            left: clone_tree(&b.left),
            right: clone_tree(&b.right),
        })),
    }
}

// 生成结点数为 n 的所有满二叉树（各结果互不共享节点）
fn constr894(n: usize) -> Vec<Option<Box<TreeNode>>> {
    let mut res: Vec<Option<Box<TreeNode>>> = Vec::new();
    if n == 1 {
        res.push(Some(Box::new(TreeNode { val: 0, left: None, right: None }))); // 单叶
        return res;
    }
    let mut i = 1;
    while i < n {
        // 左子树 i 个，右子树 n-i-1 个
        let ls = constr894(i);
        let rs = constr894(n - i - 1);
        for l in ls.iter() {
            for r in rs.iter() {
                let m = TreeNode { val: 0, left: clone_tree(l), right: clone_tree(r) };
                res.push(Some(Box::new(m)));
            }
        }
        i += 2;
    }
    res
}

impl Solution {
    pub fn all_possible_fbt(n: i32) -> Vec<Option<Box<TreeNode>>> {
        constr894(n as usize)
    }
}
