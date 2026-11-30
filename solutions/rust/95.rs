// 95. Unique Binary Search Trees II
impl Solution {
    // 深拷贝一棵子树，便于在多个组合间复制结构
    fn clone_tree(node: &Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        match node {
            None => None,
            Some(n) => Some(Box::new(TreeNode {
                val: n.val,
                left: Self::clone_tree(&n.left),
                right: Self::clone_tree(&n.right),
            })),
        }
    }

    // 深度优先，构造值域 [l, r] 上的所有 BST
    fn dfs(l: i32, r: i32) -> Vec<Option<Box<TreeNode>>> {
        if r < l {
            return vec![None]; // 边界条件：空节点
        }

        let mut arr: Vec<Option<Box<TreeNode>>> = Vec::new();
        for m in l..=r {
            // 枚举每个可能的根节点值
            let left = Self::dfs(l, m - 1); // 左子树的所有情况
            let right = Self::dfs(m + 1, r); // 右子树的所有情况

            for l_node in &left {
                for r_node in &right {
                    // 构造新的根节点，左右子树深拷贝连接
                    let new_tree = Some(Box::new(TreeNode {
                        val: m,
                        left: Self::clone_tree(l_node),
                        right: Self::clone_tree(r_node),
                    }));
                    arr.push(new_tree); // 收集所有可能的树结构
                }
            }
        }
        arr
    }

    // 生成 1..n 的所有结构不同的二叉搜索树
    pub fn generate_trees(n: i32) -> Vec<Option<Box<TreeNode>>> {
        let result = Self::dfs(1, n);
        // 如果结果中只有一个空节点，返回空列表；否则返回所有树结构
        if result.len() == 1 && result[0].is_none() {
            return vec![];
        }
        result
    }
}
