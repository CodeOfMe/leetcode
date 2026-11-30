// 223. Rectangle Area
impl Solution {
    // 计算两个矩形的总面积减去重叠部分面积
    pub fn compute_area(ax1: i32, ay1: i32, ax2: i32, ay2: i32, bx1: i32, by1: i32, bx2: i32, by2: i32) -> i32 {
        // 计算每个矩形的宽度和高度
        let width_a = (ax1 - ax2).abs();
        let height_a = (ay1 - ay2).abs();
        let width_b = (bx1 - bx2).abs();
        let height_b = (by1 - by2).abs();

        // 计算重叠部分的宽度和高度
        let overlap_width = (ax2.min(bx2) - ax1.max(bx1)).max(0);
        let overlap_height = (ay2.min(by2) - ay1.max(by1)).max(0);

        // 如果没有重叠，交集面积为 0
        let intersection_area = if overlap_width > 0 && overlap_height > 0 {
            overlap_width * overlap_height
        } else {
            0
        };

        // 总面积减去交集面积得到不重叠部分的面积
        width_a * height_a + width_b * height_b - intersection_area
    }
}
