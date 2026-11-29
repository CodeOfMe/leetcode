// 865. Smallest Subtree with all the Deepest Nodes
use std::collections::HashSet;

impl Solution {
    // 第一次 DFS：记录最大深度 l 及该深度上所有节点值 deepest
    fn dfs(node: Option<&Box<TreeNode>>, depth: i32, l: &mut i32, deepest: &mut HashSet<i32>) {
        if let Some(n) = node {
            if depth > *l {
                deepest.clear();
                deepest.insert(n.val);
                *l = depth;
            } else if depth == *l {
                deepest.insert(n.val);
            }
            Self::dfs(n.left.as_ref(), depth + 1, l, deepest);
            Self::dfs(n.right.as_ref(), depth + 1, l, deepest);
        }
    }

    // 第二次 DFS：返回子树里的值集合；覆盖全部最深值时记录答案并清空
    fn dfs2(
        node: Option<&Box<TreeNode>>,
        deepest: &HashSet<i32>,
        res: &mut Option<i32>,
    ) -> HashSet<i32> {
        let mut total: HashSet<i32> = HashSet::new();
        if let Some(n) = node {
            let l = Self::dfs2(n.left.as_ref(), deepest, res);
            let r = Self::dfs2(n.right.as_ref(), deepest, res);
            total.extend(l);
            total.extend(r);
            total.insert(n.val);
            if deepest.iter().all(|v| total.contains(v)) {
                *res = Some(n.val); // 包含全部最深叶子的最小子树根（按值定位）
                return HashSet::new();
            }
        }
        total
    }

    // 返回最深叶子节点的最近公共祖先（由于 TreeNode 用 Box 持有，这里返回其节点值）
    pub fn subtree_with_all_deepest(root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let mut l = 0;
        let mut deepest: HashSet<i32> = HashSet::new();
        Self::dfs(root.as_ref(), 0, &mut l, &mut deepest);
        let mut res: Option<i32> = None;
        Self::dfs2(root.as_ref(), &deepest, &mut res);
        // 在树里按值找回该节点（LeetCode 保证节点值互不相同）
        Self::find(root.as_ref(), res)
    }

    // 按值在树中查找节点，返回其克隆 Box
    fn find(node: Option<&Box<TreeNode>>, val: Option<i32>) -> Option<Box<TreeNode>> {
        let val = val?;
        let n = node?;
        if n.val == val {
            return Some(Box::new(Self::clone_node(Some(n))));
        }
        let l = Self::find(n.left.as_ref(), Some(val));
        if l.is_some() {
            return l;
        }
        Self::find(n.right.as_ref(), Some(val))
    }

    // 深拷贝一个子树节点
    fn clone_node(node: Option<&Box<TreeNode>>) -> TreeNode {
        let n = node.unwrap();
        TreeNode {
            val: n.val,
            left: n.left.as_ref().map(|x| Box::new(Self::clone_node(Some(x)))),
            right: n.right.as_ref().map(|x| Box::new(Self::clone_node(Some(x)))),
        }
    }
}
