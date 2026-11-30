// 881. Boats to Rescue People
impl Solution {
    pub fn num_rescue_boats(mut people: Vec<i32>, limit: i32) -> i32 {
        // 排序后双指针配对
        people.sort_unstable();
        let mut l = 0i32;
        let mut r = people.len() as i32 - 1;
        let mut cnt = 0;
        while l <= r {
            let ls = l as usize;
            let rs = r as usize;
            if l != r && people[ls] + people[rs] > limit {
                // 最轻与最重超限，重的单独一艘
                r -= 1;
            } else {
                l += 1;
                r -= 1;
            }
            cnt += 1;
        }
        cnt
    }
}
