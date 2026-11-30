// 976. Largest Perimeter Triangle
impl Solution {
    pub fn largest_perimeter(mut a: Vec<i32>) -> i32 {
        // 排序后从大到小检查相邻三边能否构成三角形，返回第一个（最大）周长
        a.sort_unstable();
        let n = a.len();
        if n >= 3 {
            for i in (2..n).rev() {
                if a[i] < a[i - 1] + a[i - 2] {
                    return a[i] + a[i - 1] + a[i - 2];
                }
            }
        }
        0
    }
}
