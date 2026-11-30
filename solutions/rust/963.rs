// 963. Minimum Area Rectangle II
use std::collections::HashSet;

impl Solution {
    // 最小自由矩形面积：三重枚举顶点 i<j<k，若以 i 为直角顶点
    // （向量 i->j 与 i->k 垂直）且第四点存在，则构成矩形，取最小面积。
    pub fn min_area_free_rect(points: Vec<Vec<i32>>) -> f64 {
        let st: HashSet<(i32, i32)> = points.iter().map(|p| (p[0], p[1])).collect();
        let n = points.len();
        let mut mn = f64::INFINITY;
        for i in 0..n {
            let (x1, y1) = (points[i][0], points[i][1]);
            for j in i + 1..n {
                let (x2, y2) = (points[j][0], points[j][1]);
                for k in j + 1..n {
                    let (x3, y3) = (points[k][0], points[k][1]);
                    // 检查 i 处是否为直角：(x3-x1)*(x2-x1)+(y3-y1)*(y2-y1)==0
                    if (x3 - x1) * (x2 - x1) + (y3 - y1) * (y2 - y1) != 0 {
                        continue;
                    }
                    let x4 = x3 + (x2 - x1);
                    let y4 = y3 + (y2 - y1);
                    if !st.contains(&(x4, y4)) {
                        continue;
                    }
                    let a1 = ((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)) as f64;
                    let a2 = ((x3 - x1) * (x3 - x1) + (y3 - y1) * (y3 - y1)) as f64;
                    mn = mn.min(a1.sqrt() * a2.sqrt());
                }
            }
        }
        if mn.is_infinite() { 0.0 } else { mn }
    }
}
