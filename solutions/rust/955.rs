// 955. Delete Columns to Make Sorted II
impl Solution {
    pub fn min_deletion_size(a: Vec<String>) -> i32 {
        // 忠实还原 Python：cur 恒为等值，列需删除当且仅当该列自上而下非降被破坏
        let m = a[0].len();
        let mut res = 0;
        for c in 0..m {
            for i in 0..(a.len().saturating_sub(1)) {
                if a[i].as_bytes()[c] > a[i + 1].as_bytes()[c] { res += 1; break; } // 该列破坏有序
            }
        }
        res
    }
}
