// 430. 扁平化多级双向链表
// 用节点栈 DFS 下钻 child 分支，忠实还原 Python 的迭代栈写法
use std::cell::RefCell;
use std::rc::Rc;

// 多维双向链表节点：prev/next/child
#[derive(PartialEq, Eq, Clone, Debug)]
pub struct Node {
    pub val: i32,
    pub prev: Option<Rc<RefCell<Node>>>,
    pub next: Option<Rc<RefCell<Node>>>,
    pub child: Option<Rc<RefCell<Node>>>,
}

impl Solution {
    pub fn flatten(&mut self, head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut stack: Vec<Rc<RefCell<Node>>> = Vec::new();
        let root = head.clone();
        let mut cur = head;
        while !stack.is_empty() || cur.is_some() {
            let node = cur.clone().unwrap();
            let child = node.borrow().child.clone();
            if let Some(child) = child {
                if let Some(nxt) = node.borrow().next.clone() {
                    stack.push(nxt);
                }
                child.borrow_mut().prev = Some(node.clone());
                node.borrow_mut().child = None;
                node.borrow_mut().next = Some(child.clone());
                cur = Some(child);
            } else {
                let nxt = node.borrow().next.clone();
                if nxt.is_none() && !stack.is_empty() {
                    let popped = stack.pop().unwrap();
                    popped.borrow_mut().prev = Some(node.clone());
                    node.borrow_mut().next = Some(popped.clone());
                    cur = Some(popped);
                } else {
                    cur = nxt;
                }
            }
        }
        root
    }
}
