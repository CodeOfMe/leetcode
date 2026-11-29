// 1014. Best Sightseeing Pair
impl Solution {
    pub fn max_score_sightseeing_pair(a: Vec<i32>) -> i32 {
        let mut pre = 0i32;
        let mut mx = i32::MIN; // 对应 -inf
        for (j, &x) in a.iter().enumerate() {
            mx = mx.max(pre + x - j as i32);
            pre = pre.max(x + j as i32);
        }
        mx
    }
}
