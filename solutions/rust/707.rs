// 707. Design Linked List
use std::cell::RefCell;
use std::rc::Rc;

struct DNode {
    val: i32,
    pre: Option<Rc<RefCell<DNode>>>,
    next: Option<Rc<RefCell<DNode>>>,
}

struct MyLinkedList {
    head: Rc<RefCell<DNode>>,
    tail: Rc<RefCell<DNode>>,
    size: i32,
}

impl MyLinkedList {
    // 头尾哨兵节点
    fn new() -> Self {
        let head = Rc::new(RefCell::new(DNode { val: -1, pre: None, next: None }));
        let tail = Rc::new(RefCell::new(DNode { val: -1, pre: None, next: None }));
        head.borrow_mut().next = Some(tail.clone());
        tail.borrow_mut().pre = Some(head.clone());
        MyLinkedList { head, tail, size: 0 }
    }

    // 在 preNode 之后插入新节点
    fn add(&mut self, pre_node: &Rc<RefCell<DNode>>, val: i32) {
        let nxt = pre_node.borrow().next.clone().unwrap();
        let node = Rc::new(RefCell::new(DNode { val, pre: Some(pre_node.clone()), next: Some(nxt.clone()) }));
        nxt.borrow_mut().pre = Some(node.clone());
        pre_node.borrow_mut().next = Some(node);
        self.size += 1;
    }

    // 移除指定节点
    fn remove(node: &Rc<RefCell<DNode>>) {
        let pre = node.borrow().pre.clone().unwrap();
        let next = node.borrow().next.clone().unwrap();
        pre.borrow_mut().next = Some(next.clone());
        next.borrow_mut().pre = Some(pre);
    }

    // 从 cur 向后走 (end-start) 步
    fn forward(start: i32, end: i32, mut cur: Rc<RefCell<DNode>>) -> Rc<RefCell<DNode>> {
        while start != end {
            let nx = cur.borrow().next.clone().unwrap();
            cur = nx;
        }
        cur
    }

    // 从 cur 向前走 (start-end) 步
    fn backward(start: i32, end: i32, mut cur: Rc<RefCell<DNode>>) -> Rc<RefCell<DNode>> {
        while start != end {
            let pv = cur.borrow().pre.clone().unwrap();
            cur = pv;
        }
        cur
    }

    fn get(&self, index: i32) -> i32 {
        if index >= 0 && index <= self.size / 2 {
            Self::forward(0, index, self.head.borrow().next.clone().unwrap()).borrow().val
        } else if self.size / 2 < index && index < self.size {
            Self::backward(self.size - 1, index, self.tail.borrow().pre.clone().unwrap()).borrow().val
        } else {
            -1
        }
    }

    fn add_at_head(&mut self, val: i32) {
        let head = self.head.clone();
        self.add(&head, val);
    }

    fn add_at_tail(&mut self, val: i32) {
        let pre = self.tail.borrow().pre.clone().unwrap();
        self.add(&pre, val);
    }

    fn add_at_index(&mut self, index: i32, val: i32) {
        if index >= 0 && index <= self.size / 2 {
            let f = Self::forward(0, index, self.head.borrow().next.clone().unwrap());
            let pre = f.borrow().pre.clone().unwrap();
            self.add(&pre, val);
        } else if self.size / 2 < index && index <= self.size {
            let f = Self::backward(self.size, index, self.tail.clone());
            let pre = f.borrow().pre.clone().unwrap();
            self.add(&pre, val);
        }
    }

    fn delete_at_index(&mut self, index: i32) {
        if index >= 0 && index <= self.size / 2 {
            let node = Self::forward(0, index, self.head.borrow().next.clone().unwrap());
            Self::remove(&node);
            self.size -= 1;
        } else if self.size / 2 < index && index < self.size {
            let node = Self::backward(self.size - 1, index, self.tail.borrow().pre.clone().unwrap());
            Self::remove(&node);
            self.size -= 1;
        }
    }
}
