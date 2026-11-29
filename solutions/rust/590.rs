// 590. N-ary Tree Postorder Traversal
use std::cell::RefCell;
use std::rc::Rc;

#[derive(Debug, PartialEq, Eq)]
pub struct Node {
    pub val: i32,
    pub children: Vec<Rc<RefCell<Node>>>,
}

impl Solution {
    // 用栈做后序遍历：根->子节点入栈，最后整体反转得到后序
    pub fn postorder(root: Option<Rc<RefCell<Node>>>) -> Vec<i32> {
        let mut ret: Vec<i32> = Vec::new();
        let root = match root {
            None => return ret,
            Some(r) => r,
        };
        let mut stack: Vec<Rc<RefCell<Node>>> = vec![root];
        while let Some(node) = stack.pop() {
            ret.push(node.borrow().val);
            // 正序压栈，弹出时即为逆序
            let children = node.borrow().children.clone();
            for child in children {
                stack.push(child);
            }
        }
        // 整体反转得到后序
        ret.reverse();
        ret
    }
}
