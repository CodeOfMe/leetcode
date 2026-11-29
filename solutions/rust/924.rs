// 924. Minimize Malware Spread
use std::collections::BTreeSet;

impl Solution {
    fn dfs(graph: &Vec<Vec<i32>>, i: usize, seen: &mut Vec<bool>) {
        seen[i] = true;
        for j in 0..graph[i].len() {
            if graph[i][j] != 0 && !seen[j] {
                Self::dfs(graph, j, seen);
            }
        }
    }

    // 找到移除后能减少最多感染节点的初始节点；若无则返回最小的初始节点
    pub fn min_malware_spread(graph: Vec<Vec<i32>>, initial: Vec<i32>) -> i32 {
        let n = graph.len();
        let mut initials = vec![false; n];
        let initial_set: BTreeSet<i32> = initial.iter().cloned().collect();
        for &v in &initial_set {
            initials[v as usize] = true;
        }

        // rank: 连通分量大小 -> 唯一初始感染节点（首个即最小节点）
        let mut rank_size: Vec<i32> = Vec::new();
        let mut rank_node: Vec<i32> = Vec::new();

        for &node in &initial_set {
            let mut seen = vec![false; n];
            Self::dfs(&graph, node as usize, &mut seen);
            // 检查当前节点是否是该连通分量内唯一的初始感染节点
            let mut sz = 0;
            let mut init_count = 0;
            for i in 0..n {
                if seen[i] {
                    sz += 1;
                    if initials[i] {
                        init_count += 1;
                    }
                }
            }
            if init_count == 1 && !rank_size.contains(&sz) {
                rank_size.push(sz);
                rank_node.push(node);
            }
        }
        if rank_size.is_empty() {
            return *initial_set.iter().next().unwrap(); // 最小初始节点
        }
        let mut best = rank_node[0];
        let mut best_sz = rank_size[0];
        for r in 1..rank_size.len() {
            if rank_size[r] > best_sz {
                best_sz = rank_size[r];
                best = rank_node[r];
            }
        }
        best
    }
}
