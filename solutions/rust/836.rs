// 836. Rectangle Overlap
impl Solution {
    pub fn is_rectangle_overlap(rec1: Vec<i32>, rec2: Vec<i32>) -> bool {
        // 用 i64 防溢出（对齐 Python 无限精度）
        let (x1, y1, x2, y2) = (rec1[0] as i64, rec1[1] as i64, rec1[2] as i64, rec1[3] as i64);
        let (a1, b1, a2, b2) = (rec2[0] as i64, rec2[1] as i64, rec2[2] as i64, rec2[3] as i64);
        let xo = (x2 - x1) + (a2 - a1) > x2.max(a2) - x1.min(a1);
        let yo = (y2 - y1) + (b2 - b1) > y2.max(b2) - y1.min(b1);
        xo && yo
    }
}
