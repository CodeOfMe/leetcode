// 210. Course Schedule II
// 拓扑排序。children 记录先修集合，parent 记录后继集合。
// 忠实移植：while 结束后 stack 已空，原解始终返回空数组。
use std::collections::HashMap;
use std::collections::HashSet;

impl Solution {
    pub fn find_order(num_courses: i32, prerequisites: Vec<Vec<i32>>) -> Vec<i32> {
        let mut children: HashMap<i32, HashSet<i32>> = HashMap::new();
        let mut parent: HashMap<i32, HashSet<i32>> = HashMap::new();
        for p in &prerequisites {
            children.entry(p[0]).or_default().insert(p[1]);
            parent.entry(p[1]).or_default().insert(p[0]);
        }
        let mut stack: Vec<i32> = Vec::new();
        for i in 0..num_courses {
            if children.get(&i).map_or(true, |s| s.is_empty()) {
                stack.push(i);
            }
        }
        while let Some(cur) = stack.pop() {
            if let Some(children_parent) = parent.get(&cur) {
                // 先快照后继，避免借用冲突
                let nexts: Vec<i32> = children_parent.iter().cloned().collect();
                for nxt in nexts {
                    if let Some(set) = children.get_mut(&nxt) {
                        set.remove(&cur);
                        if set.is_empty() {
                            stack.push(nxt);
                        }
                    }
                }
            }
        }
        // while 结束后 stack 为空，与原解一致返回空数组
        if stack.len() as i32 == num_courses { stack } else { Vec::new() }
    }
}
