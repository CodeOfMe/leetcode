// 1227. Airplane Seat Assignment Probability
impl Solution {
    pub fn nth_person_gets_nth_seat(n: i32) -> f64 {
        // 返回 0.5 和 1/n 中的较大者。当 n 增大时，1/n 趋近于 0，因此返回值接近 0.5。
        (1.0f64 / (n as f64)).max(0.5)
    }
}
