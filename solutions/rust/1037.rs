// 1037. Valid Boomerang
impl Solution {
    // 三点共线的判定：用叉积（等价于斜率不相等），避免除法。
    // (p0.x - p1.x) * (p0.y - p2.y) != (p0.x - p2.x) * (p0.y - p1.y) 则不共线。
    pub fn is_boomerang(p: Vec<Vec<i32>>) -> bool {
        let a = (p[0][0] - p[1][0]) as i64 * (p[0][1] - p[2][1]) as i64;
        let b = (p[0][0] - p[2][0]) as i64 * (p[0][1] - p[1][1]) as i64;
        a != b
    }
}
