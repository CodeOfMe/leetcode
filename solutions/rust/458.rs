// 458. Poor Pigs
impl Solution {
    // 每只猪有 (minutesToTest / minutesToDie + 1) 种状态，
    // pigs 只猪能编码 states^pigs 个桶，找到最小的 pigs 使其 >= buckets。
    pub fn poor_pigs(buckets: i32, minutes_to_die: i32, minutes_to_test: i32) -> i32 {
        let states = minutes_to_test / minutes_to_die + 1;
        let mut pigs = 0;
        let mut cover: i64 = 1; // states^pigs
        while cover < buckets as i64 {
            cover *= states as i64;
            pigs += 1;
        }
        pigs
    }
}
