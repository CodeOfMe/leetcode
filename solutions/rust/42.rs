// 42. Trapping Rain Water
impl Solution {
    pub fn trap(height: Vec<i32>) -> i32 {
        // 先用 left 记录每个位置左侧最高墙的高度，再反向遍历统计储水量
        let n = height.len();
        let mut left = vec![0i32; n];
        let mut res: i32 = 0;
        let mut l: i32 = 0;
        for i in 0..n {
            left[i] = l;
            if height[i] > l { l = height[i]; }
        }
        let mut r: i32 = 0;
        let mut i = n;
        while i > 0 {
            i -= 1;
            let roof = if left[i] < r { left[i] } else { r };
            if roof > height[i] { res += roof - height[i]; }
            if height[i] > r { r = height[i]; }
        }
        res
    }
}
