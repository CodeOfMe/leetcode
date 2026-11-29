// 708. Insert into a Sorted Circular Linked List
// 循环链表用 Rc<RefCell<Node>> 表示，可共享引用并原地修改。
use std::cell::RefCell;
use std::rc::Rc;

#[derive(Debug)]
struct Node {
    val: i32,
    next: Option<Rc<RefCell<Node>>>,
}

impl Solution {
    pub fn insert(head: Option<Rc<RefCell<Node>>>, insert_val: i32) -> Option<Rc<RefCell<Node>>> {
        // 空链表：构造自环单节点
        let head = match head {
            None => {
                let node = Rc::new(RefCell::new(Node { val: insert_val, next: None }));
                node.borrow_mut().next = Some(node.clone());
                return Some(node);
            }
            Some(h) => h,
        };
        let root = head.clone();
        // mn/mx 哨兵（仅用于比较 val），循环中会被替换为真实节点
        let mut mn = Rc::new(RefCell::new(Node { val: i32::MAX, next: None }));
        let mut mx = Rc::new(RefCell::new(Node { val: i32::MIN, next: None }));
        let mut cur = head.clone();
        loop {
            if cur.borrow().val > mx.borrow().val {
                mx = cur.clone();
            }
            if cur.borrow().val < mn.borrow().val {
                mn = cur.clone();
            }
            let next_val = cur.borrow().next.as_ref().unwrap().borrow().val;
            // 落在正常升序区间，或处于尾到头的断点
            if (cur.borrow().val <= insert_val && insert_val <= next_val)
                || (insert_val >= cur.borrow().val && cur.borrow().val > next_val)
            {
                let nxt = cur.borrow().next.clone().unwrap();
                let node = Rc::new(RefCell::new(Node { val: insert_val, next: Some(nxt) }));
                cur.borrow_mut().next = Some(node);
                return Some(root);
            }
            let nx = cur.borrow().next.clone().unwrap();
            cur = nx;
            if Rc::ptr_eq(&cur, &root) {
                break;
            }
        }
        if insert_val > mx.borrow().val {
            let mx_next = mx.borrow().next.clone();
            let node = Rc::new(RefCell::new(Node { val: insert_val, next: mx_next }));
            mx.borrow_mut().next = Some(node);
        } else {
            let mn_next = mn.borrow().next.clone();
            let node = Rc::new(RefCell::new(Node { val: insert_val, next: mn_next }));
            mn.borrow_mut().next = Some(node.clone());
            let t = mn.borrow().val;
            mn.borrow_mut().val = node.borrow().val;
            node.borrow_mut().val = t;
        }
        Some(root)
    }
}
