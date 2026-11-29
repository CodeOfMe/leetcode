// 747. Largest Number At Least Twice of Others
impl Solution {
    pub fn dominant_index(nums: Vec<i32>) -> i32 {
        // 找最大值 mx 及其索引
        let mut mx = nums[0];
        let mut idx = 0usize;
        for i in 1..nums.len() {
            if nums[i] > mx {
                mx = nums[i];
                idx = i;
            }
        }
        // 检查其余元素是否都 <= mx/2（用 num*2 <= mx 避免整除）
        for &x in &nums {
            if x < mx && (x as i64) * 2 > mx as i64 {
                return -1;
            }
        }
        idx as i32
    }
}
