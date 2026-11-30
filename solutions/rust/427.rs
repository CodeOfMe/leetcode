// 427. Construct Quad Tree
use std::cell::RefCell;
use std::rc::Rc;

// 四叉树节点
#[derive(Debug, Clone)]
pub struct Node {
    pub val: bool,
    pub is_leaf: bool,
    pub top_left: Option<Rc<RefCell<Node>>>,
    pub top_right: Option<Rc<RefCell<Node>>>,
    pub bottom_left: Option<Rc<RefCell<Node>>>,
    pub bottom_right: Option<Rc<RefCell<Node>>>,
}

impl Solution {
    pub fn construct(grid: Vec<Vec<i32>>) -> Option<Rc<RefCell<Node>>> {
        if grid.is_empty() {
            return None;
        }
        let n = grid.len();
        Self::dfs(&grid, 0, 0, n)
    }

    // 深度优先递归构建四叉树
    fn dfs(grid: &Vec<Vec<i32>>, x: usize, y: usize, l: usize) -> Option<Rc<RefCell<Node>>> {
        if l == 1 {
            return Some(Rc::new(RefCell::new(Node {
                val: grid[x][y] == 1,
                is_leaf: true,
                top_left: None,
                top_right: None,
                bottom_left: None,
                bottom_right: None,
            })));
        }
        let half = l / 2;
        let t_left = Self::dfs(grid, x, y, half);          // 左上
        let t_right = Self::dfs(grid, x, y + half, half);  // 右上
        let b_left = Self::dfs(grid, x + half, y, half);   // 左下
        let b_right = Self::dfs(grid, x + half, y + half, half); // 右下

        let val = t_left.as_ref().unwrap().borrow().val
            || t_right.as_ref().unwrap().borrow().val
            || b_left.as_ref().unwrap().borrow().val
            || b_right.as_ref().unwrap().borrow().val;

        let merge = {
            let tl = t_left.as_ref().unwrap().borrow();
            let tr = t_right.as_ref().unwrap().borrow();
            let bl = b_left.as_ref().unwrap().borrow();
            let br = b_right.as_ref().unwrap().borrow();
            tl.is_leaf && tr.is_leaf && bl.is_leaf && br.is_leaf
                && tl.val == tr.val && tl.val == bl.val && tl.val == br.val
        };

        if merge {
            // 所有子节点都是叶子且值相同，合并为一个叶子结点
            Some(Rc::new(RefCell::new(Node {
                val,
                is_leaf: true,
                top_left: None,
                top_right: None,
                bottom_left: None,
                bottom_right: None,
            })))
        } else {
            // 否则返回非叶子结点
            Some(Rc::new(RefCell::new(Node {
                val,
                is_leaf: false,
                top_left: t_left,
                top_right: t_right,
                bottom_left: b_left,
                bottom_right: b_right,
            })))
        }
    }
}
