// 116. Populating Next Right Pointers in Each Node
use std::cell::RefCell;
use std::collections::VecDeque;
use std::rc::Rc;

#[derive(Debug, PartialEq, Eq)]
pub struct Node {
    pub val: i32,
    pub left: Option<Rc<RefCell<Node>>>,
    pub right: Option<Rc<RefCell<Node>>>,
    pub next: Option<Rc<RefCell<Node>>>,
}

impl Node {
    #[inline]
    pub fn new(val: i32) -> Self {
        Node { val, left: None, right: None, next: None }
    }
}

impl Solution {
    // 队列层序遍历，记录上一节点及其层级；同层则 prev.next 指向当前
    pub fn connect(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let root = match root {
            None => return None,
            Some(r) => r,
        };
        let mut q: VecDeque<(Rc<RefCell<Node>>, usize)> = VecDeque::new();
        q.push_back((root.clone(), 1));
        let mut prev: Option<(Rc<RefCell<Node>>, usize)> = None;
        while let Some((curr, pos)) = q.pop_front() {
            // 非首个且与上一节点同层，则连接
            if let Some((p, ppos)) = &prev {
                if *ppos == pos {
                    p.borrow_mut().next = Some(curr.clone());
                }
            }
            prev = Some((curr.clone(), pos));
            // 把左右子节点入队
            let (l, r) = {
                let n = curr.borrow();
                (n.left.clone(), n.right.clone())
            };
            if let Some(c) = l {
                q.push_back((c, pos + 1));
            }
            if let Some(c) = r {
                q.push_back((c, pos + 1));
            }
        }
        Some(root)
    }
}
