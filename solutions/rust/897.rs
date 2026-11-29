// 897. Increasing Order Search Tree
use std::collections::HashMap;

// 节点表项：(val, left_id, right_id)
type Tab = HashMap<i32, (i32, Option<i32>, Option<i32>)>;

fn dump(t: &mut Tab, node: &Option<Box<TreeNode>>, next: &mut i32) -> Option<i32> {
    match node {
        None => None,
        Some(b) => {
            let id = *next; *next += 1;
            let left = dump(t, &b.left, next);
            let right = dump(t, &b.right, next);
            t.insert(id, (b.val, left, right));
            Some(id)
        }
    }
}

fn rebuild(t: &Tab, id: Option<i32>) -> Option<Box<TreeNode>> {
    match id {
        None => None,
        Some(i) => {
            let (val, l, r) = t[&i];
            Some(Box::new(TreeNode { val, left: rebuild(t, l), right: rebuild(t, r) }))
        }
    }
}

fn dfs(t: &mut Tab, root: Option<i32>, tail: Option<i32>) -> Option<i32> {
    match root {
        None => tail,
        Some(r) => {
            let (_, left, right) = t[&r];
            let res = dfs(t, left, Some(r)); // 先处理左子树
            let new_right = dfs(t, right, tail); // 处理右子树并接上 tail
            let entry = t.get_mut(&r).unwrap();
            entry.1 = None;                  // 清除左指针保证单调
            entry.2 = new_right;
            res
        }
    }
}

impl Solution {
    pub fn increasing_bst(root: Option<Box<TreeNode>>) -> Option<Box<TreeNode>> {
        let mut t: Tab = HashMap::new();
        let mut next_id = 0i32;
        let root_id = dump(&mut t, &root, &mut next_id);
        let new_root = dfs(&mut t, root_id, None);
        rebuild(&t, new_root)
    }
}
