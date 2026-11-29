// 797. All Paths From Source to Target
impl Solution {
    pub fn all_paths_source_target(graph: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        // 用 DFS 找出从源点到目标点的所有路径。
        // graph 为邻接表。
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut path = vec![0];
        Solution::dfs(&graph, 0, &mut path, &mut res);
        res
    }
}

impl Solution {
    fn dfs(graph: &Vec<Vec<i32>>, i: usize, path: &mut Vec<i32>, res: &mut Vec<Vec<i32>>) {
        let target = graph.len() - 1;
        if i == target {
            // 到达目标节点，记录当前路径
            res.push(path.clone());
            return;
        }
        // 对当前节点的所有邻居递归寻找路径
        for index in graph[i].iter() {
            let nxt = *index as usize;
            path.push(*index);
            Solution::dfs(graph, nxt, path, res);
            path.pop();
        }
    }
}
