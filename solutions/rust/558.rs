// 558. Intersection of Two Quad Trees
use std::cell::RefCell;
use std::rc::Rc;

// 四叉树节点：val/is_leaf 为布尔，非叶子有四个子区域
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Node {
    pub val: bool,
    pub is_leaf: bool,
    pub top_left: Option<Rc<RefCell<Node>>>,
    pub top_right: Option<Rc<RefCell<Node>>>,
    pub bottom_left: Option<Rc<RefCell<Node>>>,
    pub bottom_right: Option<Rc<RefCell<Node>>>,
}

impl Solution {
    // 递归求两棵四叉树的按位或交集：
    // 若 q1 是叶子，返回 q1（其 val 为真）否则 q2；q2 叶子同理；
    // 否则递归四个象限，若结果都是叶子且值相同则合并成一个叶子
    pub fn intersect(
        quad_tree1: Option<Rc<RefCell<Node>>>,
        quad_tree2: Option<Rc<RefCell<Node>>>,
    ) -> Option<Rc<RefCell<Node>>> {
        let q1 = quad_tree1.unwrap();
        let q2 = quad_tree2.unwrap();
        if q1.borrow().is_leaf {
            if q1.borrow().val {
                return Some(q1);
            }
            return Some(q2);
        } else if q2.borrow().is_leaf {
            if q2.borrow().val {
                return Some(q2);
            }
            return Some(q1);
        }
        let t_left = Self::intersect(q1.borrow().top_left.clone(), q2.borrow().top_left.clone());
        let t_right = Self::intersect(q1.borrow().top_right.clone(), q2.borrow().top_right.clone());
        let b_left = Self::intersect(q1.borrow().bottom_left.clone(), q2.borrow().bottom_left.clone());
        let b_right = Self::intersect(q1.borrow().bottom_right.clone(), q2.borrow().bottom_right.clone());

        // 若四个结果都是叶子且值相同，合并为一个叶子节点
        let all_leaf_same = {
            let l = |n: &Option<Rc<RefCell<Node>>>| n.as_ref().map(|x| x.borrow().is_leaf).unwrap_or(false);
            let v = |n: &Option<Rc<RefCell<Node>>>| n.as_ref().map(|x| x.borrow().val);
            l(&t_left) && l(&t_right) && l(&b_left) && l(&b_right)
                && v(&t_left) == v(&t_right) && v(&t_left) == v(&b_left) && v(&t_left) == v(&b_right)
        };
        if all_leaf_same {
            let val = t_left.as_ref().unwrap().borrow().val;
            return Some(Rc::new(RefCell::new(Node {
                val,
                is_leaf: true,
                top_left: None,
                top_right: None,
                bottom_left: None,
                bottom_right: None,
            })));
        }
        // 非叶子节点
        Some(Rc::new(RefCell::new(Node {
            val: false,
            is_leaf: false,
            top_left: t_left,
            top_right: t_right,
            bottom_left: b_left,
            bottom_right: b_right,
        })))
    }
}
