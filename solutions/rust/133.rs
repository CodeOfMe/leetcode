// 133. Clone Graph
use std::cell::RefCell;
use std::collections::HashMap;
use std::rc::Rc;

// 图节点：与 LeetCode 一致，邻居用 Rc<RefCell<...>> 共享
#[derive(Debug)]
pub struct Node {
    pub val: i32,
    pub neighbors: Vec<Rc<RefCell<Node>>>,
}

impl Solution {
    // 用 HashMap 记录 val -> 新节点，DFS 递归创建副本
    pub fn clone_graph(node: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut visited: HashMap<i32, Rc<RefCell<Node>>> = HashMap::new();
        Self::dfs(&node, &mut visited)
    }

    fn dfs(
        node: &Option<Rc<RefCell<Node>>>,
        visited: &mut HashMap<i32, Rc<RefCell<Node>>>,
    ) -> Option<Rc<RefCell<Node>>> {
        if let Some(nd) = node {
            let v = nd.borrow().val;
            if !visited.contains_key(&v) {
                // 创建新节点并记录
                let new_node = Rc::new(RefCell::new(Node { val: v, neighbors: Vec::new() }));
                visited.insert(v, new_node.clone());
                // 递归地为所有邻居创建副本并设置邻居列表
                let nbs = nd.borrow().neighbors.clone();
                for nb in nbs {
                    let nbval = nb.borrow().val;
                    let clone = match visited.get(&nbval) {
                        Some(c) => c.clone(),
                        None => Self::dfs(&Some(nb), visited).unwrap(),
                    };
                    new_node.borrow_mut().neighbors.push(clone);
                }
                return Some(new_node);
            }
        }
        None
    }
}
