// 11. Container With Most Water
impl Solution {
    pub fn max_area(height: Vec<i32>) -> i32 {
        let mut left = 0usize;
        let mut right = height.len() - 1;
        let mut mx = 0i32;
        while left < right {
            let h = height[left].min(height[right]);
            let area = (right - left) as i32 * h;
            if area > mx { mx = area; }
            if height[left] < height[right] { left += 1; } else { right -= 1; }
        }
        mx
    }
}
