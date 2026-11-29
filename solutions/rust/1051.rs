// 1051. Height Checker
impl Solution {
    // 比较原数组与排序后数组的不同位置数
    pub fn height_checker(heights: Vec<i32>) -> i32 {
        let mut sorted = heights.clone();
        sorted.sort_unstable();
        heights.iter().zip(sorted.iter()).filter(|(a, b)| a != b).count() as i32
    }
}
