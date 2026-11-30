// 303. Range Sum Query - Immutable
#[allow(dead_code)]
pub struct NumArray {
    nums: Vec<i32>,
}

impl NumArray {
    // 前缀和：构造时原地累加，sum_range 做差 O(1)。
    pub fn new(nums: Vec<i32>) -> Self {
        let mut nums = nums;
        for i in 1..nums.len() {
            nums[i] += nums[i - 1];
        }
        NumArray { nums }
    }

    pub fn sum_range(&self, i: i32, j: i32) -> i32 {
        let i = i as usize;
        let j = j as usize;
        if i == 0 {
            self.nums[j]
        } else {
            self.nums[j] - self.nums[i - 1]
        }
    }
}
