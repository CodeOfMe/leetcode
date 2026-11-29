// 961. N-Repeated Element in Size 2N Array
impl Solution {
    pub fn repeated_n_times(a: Vec<i32>) -> i32 {
        // 题目保证仅一个元素重复，返回第一个重复出现的即可
        for i in 0..a.len() {
            for j in (i + 1)..a.len() {
                if a[i] == a[j] { return a[i]; }
            }
        }
        a[0]
    }
}
