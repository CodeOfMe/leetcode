// 559. Maximum Depth of N-ary Tree
use std::cell::RefCell;
use std::rc::Rc;

// N 叉树节点
#[derive(Debug, Clone)]
pub struct Node {
    pub val: i32,
    pub children: Vec<Option<Rc<RefCell<Node>>>>,
}

impl Solution {
    // 递归求最大深度：叶子返回 1，否则 1 + 各子树最大深度
    pub fn max_depth(root: Option<Rc<RefCell<Node>>>) -> i32 {
        match root {
            None => 0,
            Some(node) => {
                let mut best = 1; // 当前层至少贡献 1
                for child in &node.borrow().children {
                    let d = 1 + Self::max_depth(child.clone());
                    if d > best {
                        best = d;
                    }
                }
                best
            }
        }
    }
}
