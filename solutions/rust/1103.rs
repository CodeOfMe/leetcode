// 1103. Distribute Candies
impl Solution {
    pub fn distribute_candies(candies: i32, num_people: i32) -> Vec<i32> {
        let mut res = vec![0i32; num_people as usize];
        let mut candies = candies;
        let mut i: i32 = 0;
        // 每次多发一颗，轮到的人循环取模，发完为止
        while candies > 0 {
            let give = candies.min(i + 1);
            res[(i % num_people) as usize] += give;
            i += 1;
            candies -= give;
        }
        res
    }
}
