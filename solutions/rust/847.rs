// 847. Shortest Path Visiting All Nodes
use std::collections::{HashSet, VecDeque};

impl Solution {
    // 多源 BFS：状态为 (节点, 已访问节点位掩码)。从每个节点出发，
    // 第一次到达掩码全 1 的步数即答案。
    pub fn shortest_path_length(graph: Vec<Vec<i32>>) -> i32 {
        let n = graph.len();
        let final_state = (1i32 << n) - 1;
        let mut q: VecDeque<(usize, i32, i32)> = VecDeque::new(); // (node, steps, state)
        let mut memo: HashSet<(i32, usize)> = HashSet::new();
        for i in 0..n {
            q.push_back((i, 0, 1 << i));
            memo.insert((1 << i, i));
        }
        while let Some((node, steps, state)) = q.pop_front() {
            if state == final_state {
                return steps;
            }
            for &v in &graph[node] {
                let v = v as usize;
                let ns = state | (1 << v);
                if memo.insert((ns, v)) {
                    q.push_back((v, steps + 1, ns));
                }
            }
        }
        0
    }
}
