// 561. Array Partition I
impl Solution {
    // 排序后每对取较小者求和：即取排序后偶数下标元素之和
    pub fn array_pair_sum(mut nums: Vec<i32>) -> i32 {
        nums.sort_unstable();
        let mut sum = 0;
        let mut i = 0;
        while i < nums.len() {
            sum += nums[i]; // 每对中的较小者
            i += 2;
        }
        sum
    }
}
