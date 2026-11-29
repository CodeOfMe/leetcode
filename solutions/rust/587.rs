// 587. Erect the Fence
impl Solution {
    // Andrew 单调链求凸包顶点
    fn cross(o: &[i32], a: &[i32], b: &[i32]) -> i64 {
        // 计算 OA 和 OB 向量的叉积（三维向量积的 z 分量）
        (a[0] - o[0]) as i64 * (b[1] - o[1]) as i64 - (a[1] - o[1]) as i64 * (b[0] - o[0]) as i64
    }

    pub fn outer_trees(trees: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let n = trees.len();
        if n <= 1 {
            return trees;
        }
        // 按字典序排序点集
        let mut pts: Vec<Vec<i32>> = trees.clone();
        pts.sort_by(|a, b| a[0].cmp(&b[0]).then(a[1].cmp(&b[1])));

        // 构建下凸包
        let mut lower: Vec<Vec<i32>> = Vec::new();
        for p in pts.iter() {
            while lower.len() >= 2
                && Self::cross(&lower[lower.len() - 2], &lower[lower.len() - 1], p) < 0
            {
                lower.pop();
            }
            lower.push(p.clone());
        }
        // 构建上凸包
        let mut upper: Vec<Vec<i32>> = Vec::new();
        for i in (0..n).rev() {
            while upper.len() >= 2
                && Self::cross(&upper[upper.len() - 2], &upper[upper.len() - 1], &pts[i]) < 0
            {
                upper.pop();
            }
            upper.push(pts[i].clone());
        }

        // 合并去重
        let mut hull: std::collections::BTreeSet<(i32, i32)> = std::collections::BTreeSet::new();
        for p in lower.iter() {
            hull.insert((p[0], p[1]));
        }
        for p in upper.iter() {
            hull.insert((p[0], p[1]));
        }
        hull.into_iter().map(|(x, y)| vec![x, y]).collect()
    }
}
