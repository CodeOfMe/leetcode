// 149. 直线上最多的点数
// 原解用斜率计数。Rust 用约分后的整数斜率 (i64,i64) 做键, 避免浮点精度。
use std::collections::{HashMap, HashSet};

fn gcd(mut a: i64, mut b: i64) -> i64 {
    while b != 0 {
        let t = a % b;
        a = b;
        b = t;
    }
    a
}

impl Solution {
    pub fn max_points(points: Vec<Vec<i32>>) -> i32 {
        let n = points.len();
        let mut res: i32 = 0;
        let mut roots: HashSet<(i32, i32)> = HashSet::new();

        for i in 0..n {
            let p = (points[i][0], points[i][1]);
            if roots.contains(&p) {
                continue;
            }
            roots.insert(p);
            let x1 = p.0 as i64;
            let y1 = p.1 as i64;

            let mut m: HashMap<(i64, i64), i32> = HashMap::new();
            let (mut dup, mut path) = (0, 0);

            for j in 0..n {
                if i == j {
                    continue;
                }
                let x2 = points[j][0] as i64;
                let y2 = points[j][1] as i64;
                let dx = x1 - x2;
                let dy = y1 - y2;

                if dx == 0 && dy == 0 {
                    dup += 1; // 重复点
                    continue;
                }

                let key = if dx == 0 {
                    (0i64, 1i64) // 垂直线
                } else if dy == 0 {
                    (1i64, 0i64) // 水平线
                } else {
                    let g = gcd(dx.abs(), dy.abs());
                    let (mut rx, mut ry) = (dx / g, dy / g);
                    if rx < 0 {
                        rx = -rx;
                        ry = -ry;
                    }
                    (rx, ry)
                };

                let c = m.entry(key).or_insert(0);
                *c += 1;
                if *c > path {
                    path = *c;
                }
            }

            if path + dup + 1 > res {
                res = path + dup + 1;
            }
        }
        res
    }
}
