// 167. Two Sum II - Input Array Is Sorted
impl Solution {
    // 双指针法：left 从数组开头出发，right 从数组末尾出发，根据两数之和与目标值的关系调整指针。返回 1-based 索引。
    pub fn two_sum(numbers: Vec<i32>, target: i32) -> Vec<i32> {
        let n = numbers.len();
        let mut left = numbers[0];        // 左指针指向第一个元素
        let mut right = numbers[n - 1];   // 右指针指向最后一个元素
        let mut i = 0usize;               // 左指针索引偏移
        let mut j = 0usize;               // 右指针索引偏移
        loop {
            let current_sum = left + right;
            if current_sum > target {
                // 当前和大于目标值，右指针左移
                j += 1;
                right = numbers[n - 1 - j];
            } else if current_sum < target {
                // 当前和小于目标值，左指针右移
                i += 1;
                left = numbers[i];
            } else {
                // 找到正确解，返回 1-based 索引
                return vec![(i + 1) as i32, (n - j) as i32];
            }
        }
    }
}
