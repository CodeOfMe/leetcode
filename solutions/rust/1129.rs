// 1129. Shortest Path with Alternating Colors
impl Solution {
    // 从节点 i、颜色 mod 出发，步数 cnt（对应 Python 的 dfs）
    fn dfs(edge: &Vec<[Vec<i32>; 2]>, res: &mut Vec<[i32; 2]>, i: usize, color: usize, cnt: i32) {
        res[i][color] = cnt;
        for &v in &edge[i][color] {
            let v = v as usize;
            if cnt < res[v][1 - color] {
                Self::dfs(edge, res, v, 1 - color, cnt + 1);
            }
        }
    }

    pub fn shortest_alternating_paths(n: i32, red_edges: Vec<Vec<i32>>, blue_edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        const INF: i32 = 1 << 30; // 对应 float('inf')
        let mut edge: Vec<[Vec<i32>; 2]> = vec![Default::default(); n]; // edge[i][0] 红, [1] 蓝
        let mut res: Vec<[i32; 2]> = vec![[INF, INF]; n];
        for e in &red_edges {
            edge[e[0] as usize][0].push(e[1]);
        }
        for e in &blue_edges {
            edge[e[0] as usize][1].push(e[1]);
        }
        Self::dfs(&edge, &mut res, 0, 0, 0); // 红色起点
        Self::dfs(&edge, &mut res, 0, 1, 0); // 蓝色起点
        res.iter().map(|r| {
            let mn = r[0].min(r[1]);
            if mn != INF { mn } else { -1 }
        }).collect()
    }
}
