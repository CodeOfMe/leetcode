// 117. Populating Next Right Pointers in Each Node II
use std::cell::RefCell;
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
    // 用虚拟头结点串起下一层，逐层用 next 横向推进，O(1) 额外空间
    pub fn connect(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let res = root.clone();
        let dummy = Rc::new(RefCell::new(Node::new(-1))); // 虚拟头结点
        let mut tail = dummy.clone();
        let mut curr = root;
        while curr.is_some() {
            while curr.is_some() {
                // 取出当前层的左右子节点（借用后立即释放）
                let (l, r, next) = {
                    let n = curr.as_ref().unwrap().borrow();
                    (n.left.clone(), n.right.clone(), n.next.clone())
                };
                if let Some(c) = l {
                    tail.borrow_mut().next = Some(c.clone());
                    tail = c;
                }
                if let Some(c) = r {
                    tail.borrow_mut().next = Some(c.clone());
                    tail = c;
                }
                // 横向推进当前层
                curr = next;
            }
            // 进入下一层
            curr = dummy.borrow().next.clone();
            tail = dummy.clone();
            dummy.borrow_mut().next = None;
        }
        res
    }
}
