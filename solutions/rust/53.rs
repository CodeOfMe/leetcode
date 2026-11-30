// 53. Maximum Subarray
impl Solution {
    pub fn max_sub_array(nums: Vec<i32>) -> i32 {
        // sm 累计和，mn 最小前缀和，mx 最大子数组和
        let mut sm = 0i32;
        let mut mn = 0i32;
        let mut mx = i32::MIN;
        for &num in &nums {
            sm += num;
            mx = mx.max(sm - mn);
            mn = mn.min(sm);
        }
        mx
    }
}
