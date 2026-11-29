// 575. Distribute Candies
use std::collections::HashSet;

impl Solution {
    pub fn distribute_candies(candies: Vec<i32>) -> i32 {
        // 计算唯一糖果种类数
        let unique_candies: HashSet<i32> = candies.iter().cloned().collect();

        // 种类数不超过一半就全拿，否则最多只能拿一半
        let half = candies.len() / 2;
        if unique_candies.len() <= half {
            unique_candies.len() as i32
        } else {
            half as i32
        }
    }
}
