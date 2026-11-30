// 55. Jump Game
impl Solution {
    pub fn can_jump(nums: Vec<i32>) -> bool {
        // i 当前位置，mx 当前能到达的最大索引
        let n = nums.len();
        let mut i = 0usize;
        let mut mx = 0usize;
        while i < n && i <= mx {
            if nums[i] + (i as i32) >= (n - 1) as i32 {
                return true;
            }
            let reach = i + (nums[i] as usize);
            if reach > mx {
                mx = reach;
            }
            i += 1;
        }
        false
    }
}
