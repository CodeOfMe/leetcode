// 506. Relative Ranks
impl Solution {
    pub fn find_relative_ranks(score: Vec<i32>) -> Vec<String> {
        // 按分数从大到小排序，前三名奖牌，其余为名次；再按原顺序输出。
        let n = score.len();
        let mut order: Vec<usize> = (0..n).collect();
        order.sort_unstable_by(|&a, &b| score[b].cmp(&score[a]));

        let mut res = vec![String::new(); n];
        for (i, &idx) in order.iter().enumerate() {
            res[idx] = match i {
                0 => "Gold Medal".to_string(),
                1 => "Silver Medal".to_string(),
                2 => "Bronze Medal".to_string(),
                _ => (i + 1).to_string(),
            };
        }
        res
    }
}
