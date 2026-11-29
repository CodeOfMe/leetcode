// 802. Find Eventual Safe States
impl Solution {
    pub fn eventual_safe_nodes(graph: Vec<Vec<i32>>) -> Vec<i32> {
        // 三色标记 DFS：-1 未访问，0 当前路径中，1 已确认安全。
        // 若某点能到达环则不安全，否则为最终安全点。
        let mut visited = vec![-1i32; graph.len()];
        let mut res: Vec<i32> = Vec::new();
        for i in 0..graph.len() {
            if visited[i] == -1 {
                Solution::explore(&graph, i, &mut visited, &mut res);
            }
        }
        res.sort_unstable();
        res
    }
}

impl Solution {
    fn explore(graph: &Vec<Vec<i32>>, i: usize, visited: &mut Vec<i32>, res: &mut Vec<i32>) -> bool {
        visited[i] = 0;
        for &v in graph[i].iter() {
            let v = v as usize;
            // 正在访问(0)说明有环，或不安全的点也会传播不安全
            if visited[v] == 0 || (visited[v] == -1 && Solution::explore(graph, v, visited, res)) {
                return true;
            }
        }
        visited[i] = 1;
        res.push(i as i32);
        false
    }
}
