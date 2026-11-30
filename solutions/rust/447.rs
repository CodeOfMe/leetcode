// 447. Number of Boomerangs
use std::collections::HashMap;

impl Solution {
    // 对每个点统计到其它点的距离频次，相同距离 c 个贡献 c*(c-1)
    pub fn number_of_boomerangs(points: Vec<Vec<i32>>) -> i32 {
        let mut res: i32 = 0;
        for p in &points {
            let mut dic: HashMap<i32, i32> = HashMap::new();
            for q in &points {
                let dx = p[0] - q[0];
                let dy = p[1] - q[1];
                *dic.entry(dx * dx + dy * dy).or_insert(0) += 1;
            }
            for &c in dic.values() {
                res += c * (c - 1);
            }
        }
        res
    }
}
