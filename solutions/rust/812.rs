// 812. Largest Triangle Area
impl Solution {
    // 枚举所有三点组合，用鞋带公式取绝对值的一半，取最大。
    pub fn largest_triangle_area(points: Vec<Vec<i32>>) -> f64 {
        let n = points.len();
        let mut best: f64 = 0.0;
        for a in 0..n {
            for b in a + 1..n {
                for c in b + 1..n {
                    let x1 = points[a][0] as f64;
                    let y1 = points[a][1] as f64;
                    let x2 = points[b][0] as f64;
                    let y2 = points[b][1] as f64;
                    let x3 = points[c][0] as f64;
                    let y3 = points[c][1] as f64;
                    let area = 0.5
                        * (x2 * y3 + x1 * y2 + x3 * y1 - x3 * y2 - x2 * y1 - x1 * y3).abs();
                    if area > best {
                        best = area;
                    }
                }
            }
        }
        best
    }
}
