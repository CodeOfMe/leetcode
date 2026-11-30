// 822. Card Flipping Game
use std::collections::HashSet;

impl Solution {
    // 候选 = 正反面所有数字的并集，减去同一张牌正反相同的数字。取最小值，没有则返回 0。
    pub fn flip_game(fronts: Vec<i32>, backs: Vec<i32>) -> i32 {
        let mut same: HashSet<i32> = HashSet::new();
        for i in 0..fronts.len() {
            if fronts[i] == backs[i] {
                same.insert(fronts[i]);
            }
        }
        let mut best = 1001;
        for i in 0..fronts.len() {
            if !same.contains(&fronts[i]) {
                best = best.min(fronts[i]);
            }
            if !same.contains(&backs[i]) {
                best = best.min(backs[i]);
            }
        }
        if best == 1001 {
            0
        } else {
            best
        }
    }
}
