// 905. Sort Array By Parity
impl Solution {
    // 先放所有偶数，再放所有奇数，返回新数组。
    pub fn sort_array_by_parity(a: Vec<i32>) -> Vec<i32> {
        let mut res = Vec::with_capacity(a.len());
        for &x in &a { if x % 2 == 0 { res.push(x); } }   // 偶数在前
        for &x in &a { if x % 2 != 0 { res.push(x); } }   // 奇数在后
        res
    }
}
