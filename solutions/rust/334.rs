// 334. Increasing Triplet Subsequence
impl Solution {
    pub fn increasing_triplet(nums: Vec<i32>) -> bool {
        let n = nums.len();
        let mut flag = vec![false; n];
        let val: Vec<i32> = nums.clone();

        // 第一遍：标记每个位置前是否有更小值
        let mut has_mn = false;
        let mut mn = 0i32;
        for i in 0..n {
            if !has_mn || nums[i] < mn {
                mn = nums[i];
                has_mn = true;
            }
            flag[i] = !(mn >= nums[i]);
        }

        // 第二遍：在递增位里维护最小值，找更大值
        has_mn = false;
        for i in 0..n {
            if flag[i] && (!has_mn || val[i] < mn) {
                mn = val[i];
                has_mn = true;
            } else if has_mn && mn < val[i] {
                return true;
            }
        }
        false
    }
}
