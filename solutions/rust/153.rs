// 153. 寻找旋转排序数组中的最小值
// 原 Python 直接 `findMin = min`, 即取数组最小值。
impl Solution {
    pub fn find_min(nums: Vec<i32>) -> i32 {
        *nums.iter().min().unwrap_or(&0)
    }
}
