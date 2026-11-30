// 429. N-ary Tree Level Order Traversal
use std::cell::RefCell;
use std::rc::Rc;

#[derive(Debug, PartialEq, Eq)]
pub struct Node {
    pub val: i32,
    pub children: Vec<Rc<RefCell<Node>>>,
}

impl Solution {
    // 层序遍历（BFS）：q 为当前层节点，每层收集 val，再把 children 展开为下一层，直到为空。
    pub fn level_order(root: Option<Rc<RefCell<Node>>>) -> Vec<Vec<i32>> {
        let mut ret: Vec<Vec<i32>> = Vec::new();
        let mut q: Vec<Rc<RefCell<Node>>> = match root {
            Some(r) => vec![r],
            None => return ret,
        };
        while !q.is_empty() {
            let mut level: Vec<i32> = Vec::new();
            let mut next: Vec<Rc<RefCell<Node>>> = Vec::new();
            for node in q.iter() {
                level.push(node.borrow().val);
                for child in node.borrow().children.iter() {
                    next.push(child.clone());
                }
            }
            ret.push(level);
            q = next;
        }
        ret
    }
}
