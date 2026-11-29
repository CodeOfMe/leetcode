// 684. Redundant Connection
impl Solution {
    fn find(parent: &mut Vec<i32>, x: usize) -> usize {
        if parent[x] == 0 {
            return x;
        }
        let p = parent[x] as usize;
        let r = Self::find(parent, p);
        parent[x] = r as i32; // 路径压缩
        r
    }

    pub fn find_redundant_connection(edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = edges.len();
        let mut parent = vec![0i32; n + 1];
        let mut res = vec![0, 0];
        for e in &edges {
            let x = e[0];
            let y = e[1];
            let rx = Self::find(&mut parent, (x - 1) as usize);
            let ry = Self::find(&mut parent, (y - 1) as usize);
            if rx != ry {
                parent[rx] = ry as i32; // 合并
            } else {
                res = vec![x, y]; // 合并失败即冗余边
            }
        }
        res
    }
}
