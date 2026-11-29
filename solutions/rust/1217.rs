// 1217. Minimum Cost to Move Chips
impl Solution {
    // 移动到同奇偶位置成本 0，跨奇偶成本 1；统计奇偶个数取较小者
    pub fn min_cost_to_move_chips(position: Vec<i32>) -> i32 {
        let odd = position.iter().filter(|&&p| p % 2 != 0).count() as i32;
        let even = position.len() as i32 - odd;
        odd.min(even)
    }
}
