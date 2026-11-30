// 941. Valid Mountain Array
impl Solution {
    pub fn valid_mountain_array(a: Vec<i32>) -> bool {
        let n = a.len();
        if n == 0 { return false; }
        // 找最大值索引（等价于 Python 的 a.index(max(a))）
        let mut mx = a[0];
        let mut i = 0usize;
        for k in 1..n {
            if a[k] > mx { mx = a[k]; i = k; }
        }
        if !(0 < i && i < n - 1) { return false; }
        for k in 0..i {
            if !(a[k] < a[k + 1]) { return false; }
        }
        for k in i..n - 1 {
            if !(a[k] > a[k + 1]) { return false; }
        }
        true
    }
}
