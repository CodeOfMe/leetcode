// 896. Monotonic Array
impl Solution {
    pub fn is_monotonic(a: Vec<i32>) -> bool {
        let mut non_decreasing = true;
        let mut non_increasing = true;
        for i in 1..a.len() {
            if a[i] < a[i - 1] {
                non_decreasing = false; // 破坏非递减
            }
            if a[i] > a[i - 1] {
                non_increasing = false; // 破坏非递增
            }
        }
        non_decreasing || non_increasing
    }
}
