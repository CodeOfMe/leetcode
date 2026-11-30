// 810. Chalkboard Xor Game
impl Solution {
    pub fn xor_game(nums: Vec<i32>) -> bool {
        let mut xr = 0;
        for i in nums.iter() {
            xr ^= i;
        }
        xr == 0 || nums.len() % 2 == 0
    }
}
