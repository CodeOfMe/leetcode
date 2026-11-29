// 589. N-ary Tree Preorder Traversal
use std::cell::RefCell;
use std::collections::VecDeque;
use std::rc::Rc;

#[derive(Debug, PartialEq, Eq)]
pub struct Node {
    pub val: i32,
    pub children: Vec<Rc<RefCell<Node>>>,
}

impl Solution {
    // 用队列做前序遍历：每次取出队首，依次把子节点插到队首
    pub fn preorder(root: Option<Rc<RefCell<Node>>>) -> Vec<i32> {
        let mut ret: Vec<i32> = Vec::new();
        let root = match root {
            None => return ret,
            Some(r) => r,
        };
        let mut q: VecDeque<Rc<RefCell<Node>>> = VecDeque::new();
        q.push_back(root);
        while let Some(node) = q.pop_front() {
            ret.push(node.borrow().val);
            // 把 children 逆序放到队首，保证从左到右弹出
            let children = node.borrow().children.clone();
            for child in children.into_iter().rev() {
                q.push_front(child);
            }
        }
        ret
    }
}
