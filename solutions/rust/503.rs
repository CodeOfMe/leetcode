// 503. Next Greater Element II
impl Solution {
    pub fn next_greater_elements(nums: Vec<i32>) -> Vec<i32> {
        // 单调栈 + 遍历两次数组处理环形。stack 存索引，res 初始化为 -1。
        let n = nums.len();
        let mut res = vec![-1i32; n];
        let mut stack: Vec<usize> = Vec::new();
        for j in 0..2 {
            for i in 0..n {
                while let Some(&top) = stack.last() {
                    if nums[top] < nums[i] {
                        res[top] = nums[i];
                        stack.pop();
                    } else {
                        break;
                    }
                }
                if j == 1 && stack.is_empty() {
                    break;
                }
                stack.push(i);
            }
        }
        res
    }
}
