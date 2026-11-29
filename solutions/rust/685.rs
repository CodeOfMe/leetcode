// 685. Redundant Connection II
impl Solution {
    fn root(par: &[i32], i: usize) -> usize {
        if par[i] == i as i32 {
            i
        } else {
            Self::root(par, par[i] as usize)
        }
    }

    pub fn find_redundant_directed_connection(edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = edges.len();
        let mut edges = edges;
        // a==0 代表 Python 中的 None
        let mut par = vec![0i32; n + 1];
        let (mut a, mut b, mut c) = (0i32, 0i32, 0i32);
        for i in 0..n {
            let v = edges[i][1] as usize;
            if par[v] != 0 {
                a = par[v];
                b = edges[i][0];
                c = edges[i][1];
                edges[i][0] = 0; // 把重复边起点置 0
            } else {
                par[v] = edges[i][0];
            }
        }
        let mut par: Vec<i32> = (0..=n).map(|i| i as i32).collect();

        for i in 0..n {
            let u = edges[i][0];
            let v = edges[i][1];
            if u != 0 {
                if Self::root(&par, u as usize) == v as usize {
                    if a != 0 {
                        return vec![a, c];
                    }
                    return vec![u, v];
                }
                par[v as usize] = u;
            }
        }
        vec![b, c]
    }
}
