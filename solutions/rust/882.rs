// 882. Reachable Nodes In Subdivided Graph
use std::collections::HashMap;

impl Solution {
    pub fn reachable_nodes(edges: Vec<Vec<i32>>, m: i32, n: i32) -> i32 {
        let nn = n as usize;
        // 邻接表 adj[i][j] = [len, left]
        let mut adj: Vec<HashMap<i32, [i32; 2]>> = vec![HashMap::new(); nn];
        for e in &edges {
            let (a, b, l) = (e[0], e[1], e[2]);
            adj[a as usize].insert(b, [l, 0]);
            adj[b as usize].insert(a, [l, 0]);
        }
        let mut seen = vec![false; nn];

        // 队列元素 (node, moves, pre)
        let mut q: Vec<(i32, i32, i32)> = vec![(0, m, -1)];
        // BFS：逐层扩展，更新每条边可达步数上限
        while !q.is_empty() {
            let mut newq: Vec<(i32, i32, i32)> = Vec::new();
            for (i, moves, pre) in q.into_iter() {
                seen[i as usize] = true;
                let neighbors: Vec<i32> = adj[i as usize].keys().cloned().collect();
                for j in neighbors {
                    let rec = adj[i as usize].get_mut(&j).unwrap();
                    if moves > rec[1] {
                        rec[1] = moves;
                        // 能穿过这条边且非前驱则继续扩展
                        if moves > rec[0] && j != pre {
                            newq.push((j, moves - rec[0] - 1, i));
                        }
                    }
                }
            }
            q = newq;
        }

        // 每条边可达子节点数 = min(两端 left 之和, len)，加上已访问节点数
        let mut ans = 0;
        for e in &edges {
            let (a, b, l) = (e[0], e[1], e[2]);
            let la = adj[a as usize][&b][1];
            let lb = adj[b as usize][&a][1];
            ans += (la + lb).min(l);
        }
        let seen_cnt: i32 = seen.iter().filter(|&&x| x).count() as i32;
        ans + seen_cnt
    }
}
