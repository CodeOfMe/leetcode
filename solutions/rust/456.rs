// 456. 132 Pattern
impl Solution {
    // 逆序遍历，单调栈维护 s3（被弹出的最大值），当前元素小于 s3 即找到 132 模式
    pub fn find132pattern(nums: Vec<i32>) -> bool {
        let mut stack: Vec<i32> = Vec::new();
        let mut s3: i64 = i64::MIN;
        for i in (0..nums.len()).rev() {
            let x = nums[i] as i64;
            if x < s3 {
                return true;
            }
            while let Some(&top) = stack.last() {
                if (top as i64) < x {
                    s3 = top as i64;
                    stack.pop();
                } else {
                    break;
                }
            }
            stack.push(nums[i]);
        }
        false
    }
}
