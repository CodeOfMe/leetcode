// 236. Lowest Common Ancestor of a Binary Tree
use std::collections::{HashMap, HashSet};

impl Solution {
    // 取节点值
    fn val(n: &Option<Box<TreeNode>>) -> i32 {
        n.as_ref().unwrap().val
    }

    // 按值找回节点并移交所有权（题设节点值唯一）
    fn find(node: Option<Box<TreeNode>>, target: i32) -> Option<Box<TreeNode>> {
        match node {
            None => None,
            Some(mut n) => {
                if n.val == target {
                    Some(n)
                } else {
                    let l = Self::find(n.left.take(), target);
                    if l.is_some() {
                        l
                    } else {
                        Self::find(n.right.take(), target)
                    }
                }
            }
        }
    }

    // 普通二叉树：DFS 建立父指针表（按节点值索引），再走 p 的祖先链与 q 的父链求交
    pub fn lowest_common_ancestor(
        root: Option<Box<TreeNode>>,
        p: Option<Box<TreeNode>>,
        q: Option<Box<TreeNode>>,
    ) -> Option<Box<TreeNode>> {
        let (pv, qv) = (Self::val(&p), Self::val(&q));
        // parent 记录每个节点值到其父节点值的映射，根节点父为 None
        let mut parent: HashMap<i32, Option<i32>> = HashMap::new();
        let root_ref = root.as_ref().unwrap();
        parent.insert(root_ref.val, None);
        let mut stack: Vec<&TreeNode> = vec![root_ref]; // 用栈做深度优先搜索
        while !parent.contains_key(&pv) || !parent.contains_key(&qv) {
            let node = stack.pop().unwrap();
            if let Some(l) = &node.left {
                parent.insert(l.val, Some(node.val));
                stack.push(l);
            }
            if let Some(r) = &node.right {
                parent.insert(r.val, Some(node.val));
                stack.push(r);
            }
        }
        // 记录 p 的所有祖先值
        let mut ancestors: HashSet<i32> = HashSet::new();
        let mut cur = pv;
        loop {
            ancestors.insert(cur);
            match parent.get(&cur).unwrap() {
                Some(par) => cur = *par,
                None => break,
            }
        }
        // 沿 q 的父链上溯，第一个落在祖先集合里的值即最近公共祖先
        let mut curq = qv;
        while !ancestors.contains(&curq) {
            curq = parent.get(&curq).unwrap().unwrap();
        }
        Self::find(root, curq)
    }
}
