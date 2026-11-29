// 851. Loud and Rich
impl Solution {
    // DFS + 记忆化：返回节点 i 及其所有更富有邻居中安静值最小的人
    fn explore(i: usize, edges: &Vec<Vec<usize>>, quiet: &Vec<i32>, memo: &mut Vec<i32>, res: &mut Vec<i32>) -> usize {
        if memo[i] != -1 {
            return memo[i] as usize;
        }
        let mut cur_min = i;
        for &v in &edges[i] {
            let cur = Self::explore(v, edges, quiet, memo, res);
            if quiet[cur] < quiet[cur_min] {
                cur_min = cur;
            }
        }
        memo[i] = cur_min as i32;
        res[i] = cur_min as i32;
        cur_min
    }

    pub fn loud_and_rich(richer: Vec<Vec<i32>>, quiet: Vec<i32>) -> Vec<i32> {
        let n = quiet.len();
        // edges[p] 收集所有比 p 富有的人
        let mut edges = vec![vec![]; n];
        for rp in &richer {
            edges[rp[1] as usize].push(rp[0] as usize);
        }
        let mut memo = vec![-1i32; n];
        let mut res: Vec<i32> = (0..n as i32).collect();
        for i in 0..n {
            Self::explore(i, &edges, &quiet, &mut memo, &mut res);
        }
        res
    }
}
