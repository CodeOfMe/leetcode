// 928. Minimize Malware Spread II
use std::collections::BTreeSet;

impl Solution {
    // dfs 返回 true 表示从 i 出发能到达的"未访问"区域内不含任何初始感染节点
    // seen 是共享的访问集，对应 Python 闭包里的 seen 变量
    fn dfs(graph: &Vec<Vec<i32>>, initials: &[bool], seen: &mut Vec<bool>, i: usize) -> bool {
        seen[i] = true;
        for j in 0..graph[i].len() {
            if graph[i][j] != 0 && !seen[j] {
                let cond;
                if initials[j] {
                    cond = true; // j in initials
                } else {
                    cond = !Self::dfs(graph, initials, seen, j); // not dfs(j)
                }
                if cond {
                    return false; // any(...) 命中
                }
            }
        }
        true
    }

    // 找到移除后能减少最多感染节点的初始节点
    pub fn min_malware_spread(graph: Vec<Vec<i32>>, initial: Vec<i32>) -> i32 {
        let n = graph.len();
        let mut initials = vec![false; n];
        let mut res = *initial.iter().min().unwrap();
        let initial_set: BTreeSet<i32> = initial.iter().cloned().collect();
        for &v in &initial_set {
            initials[v as usize] = true;
        }

        let mut mx = 1;
        for &node in &initial_set {
            let node = node as usize;
            let mut impact = vec![false; n];
            let mut impact_count = 0;
            for j in 0..n {
                let mut seen = vec![false; n]; // seen = {node}
                seen[node] = true;
                if graph[node][j] != 0 && !initials[j] && Self::dfs(&graph, &initials, &mut seen, j) {
                    for i in 0..n {
                        if seen[i] && !impact[i] {
                            impact[i] = true;
                            impact_count += 1;
                        }
                    }
                }
            }
            if impact_count > mx {
                res = node as i32;
                mx = impact_count;
            }
        }
        res
    }
}
