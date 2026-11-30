// 908. Smallest Range I
impl Solution {
    pub fn smallest_range_i(a: Vec<i32>, k: i32) -> i32 {
        let mn = *a.iter().min().unwrap();
        let mx = *a.iter().max().unwrap();
        let l = mn + k;
        let r = mx - k;
        if l >= r { 0 } else { r - l }
    }
}
