// 729. My Calendar One
// 用二叉搜索树维护已预定的时间区间，区间互不重叠才可预定。

struct Node {
    s: i32, // 开始时间
    e: i32, // 结束时间
    left: Option<Box<Node>>,
    right: Option<Box<Node>>,
}

impl Node {
    fn new(s: i32, e: i32) -> Box<Node> {
        Box::new(Node {
            s,
            e,
            left: None,
            right: None,
        })
    }
}

pub struct MyCalendar {
    root: Option<Box<Node>>,
}

impl MyCalendar {
    pub fn new() -> Self {
        MyCalendar { root: None }
    }

    pub fn book(&mut self, start: i32, end: i32) -> bool {
        if self.root.is_none() {
            self.root = Some(Node::new(start, end));
            return true;
        }
        Self::book_helper(&mut self.root, start, end)
    }
}

impl MyCalendar {
    fn book_helper(node: &mut Option<Box<Node>>, s: i32, e: i32) -> bool {
        let node = node.as_mut().unwrap();
        if s >= node.e {
            // 新区间在当前节点右侧
            if node.right.is_some() {
                Self::book_helper(&mut node.right, s, e)
            } else {
                node.right = Some(Node::new(s, e));
                true
            }
        } else if e <= node.s {
            // 新区间在当前节点左侧
            if node.left.is_some() {
                Self::book_helper(&mut node.left, s, e)
            } else {
                node.left = Some(Node::new(s, e));
                true
            }
        } else {
            // 时间冲突
            false
        }
    }
}
