// 785. Is Graph Bipartite?
impl Solution {
    // 深度优先搜索：给邻接点分配相反的"侧"，若发现同侧冲突返回 false
    fn dfs(node: usize, side: &mut Vec<i32>, graph: &Vec<Vec<i32>>) -> bool {
        for &v in &graph[node] {
            let v = v as usize;
            if side[v] == 0 {
                side[v] = -side[node];
                if !Self::dfs(v, side, graph) {
                    return false;
                }
            } else if side[v] == side[node] {
                return false;
            }
        }
        true
    }

    // 判断图是否为二分图
    pub fn is_bipartite(graph: Vec<Vec<i32>>) -> bool {
        let mut side = vec![0i32; graph.len()]; // 0 表示未访问
        for i in 0..graph.len() {
            if side[i] == 0 {
                side[i] = 1;
            }
            if !Self::dfs(i, &mut side, &graph) {
                return false;
            }
        }
        true
    }
}
