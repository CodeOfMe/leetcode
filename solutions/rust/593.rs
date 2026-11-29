// 593. Valid Square
use std::collections::HashSet;

impl Solution {
    fn dist2(a: &Vec<i32>, b: &Vec<i32>) -> i64 {
        let dx = a[0] as i64 - b[0] as i64;
        let dy = a[1] as i64 - b[1] as i64;
        dx * dx + dy * dy
    }

    // 判断四点能否构成非退化正方形：点对距离去重后恰为 2 种且无 0
    pub fn valid_square(p1: Vec<i32>, p2: Vec<i32>, p3: Vec<i32>, p4: Vec<i32>) -> bool {
        let pts = vec![p1, p2, p3, p4];
        let mut dists: HashSet<i64> = HashSet::new();
        for i in 0..4 {
            for j in i + 1..4 {
                dists.insert(Self::dist2(&pts[i], &pts[j]));
            }
        }
        dists.len() == 2 && !dists.contains(&0)
    }
}
