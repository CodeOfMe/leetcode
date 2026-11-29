// 413. Arithmetic Slices
impl Solution {
    // 统计等差子数组个数。Python 版在末尾追加 inf 作为哨兵以闭合最后一段，
    // 这里用 i == n 的分支模拟该哨兵。
    pub fn number_of_arithmetic_slices(a: Vec<i32>) -> i32 {
        let n = a.len();
        if n < 3 {
            return 0;
        }
        let mut d: i64 = a[1] as i64 - a[0] as i64;
        let mut l: i64 = 0;
        let mut res: i64 = 0;
        let mut i: i64 = 2;
        while i <= n as i64 {
            if i == n as i64 || d != a[i as usize] as i64 - a[i as usize - 1] as i64 {
                let diff = i - l - 2;
                if diff > 0 {
                    res += diff * (diff + 1) / 2;
                }
                if i < n as i64 {
                    d = a[i as usize] as i64 - a[i as usize - 1] as i64;
                    l = i - 1;
                }
            }
            i += 1;
        }
        res as i32
    }
}
