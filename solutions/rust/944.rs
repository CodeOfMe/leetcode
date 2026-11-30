// 944. Delete Columns to Sort
impl Solution {
    // 统计所有列中存在非递增情况的列数，即需要删除的最小列数
    pub fn min_deletion_size(a: Vec<String>) -> i32 {
        let cols = a[0].len();
        let mut count = 0;
        for j in 0..cols {
            for i in 1..a.len() {
                if a[i].as_bytes()[j] < a[i - 1].as_bytes()[j] {
                    count += 1;
                    break;
                }
            }
        }
        count
    }
}
