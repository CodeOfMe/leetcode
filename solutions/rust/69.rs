// 69. Sqrt(x)
impl Solution {
    pub fn my_sqrt(x: i32) -> i32 {
        // 二分查找平方根向下取整
        let mut l: i64 = 0;
        let mut r: i64 = x as i64;
        while l <= r {
            let mid = (l + r) / 2;
            if mid * mid <= x as i64 {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        (l - 1) as i32
    }
}
