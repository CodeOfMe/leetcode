// 554. Brick Wall
use std::collections::HashMap;

impl Solution {
    // 统计每行砖块边界点（不含墙末尾）出现次数，穿过边界最多的竖线即最少穿砖数
    // 结果 = 墙高 m - 最大边界点数
    pub fn least_bricks(wall: Vec<Vec<i32>>) -> i32 {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        let m = wall.len() as i32;
        let mut mx = 0;
        for row in &wall {
            let mut x = 0;
            // 每行去掉末尾边界（墙末尾不算内部边界点）
            for j in 0..row.len().saturating_sub(1) {
                x += row[j];
                let c = cnt.entry(x).or_insert(0);
                *c += 1;
                mx = std::cmp::max(mx, *c);
            }
        }
        m - mx // 总高度减去最大边界点数
    }
}
