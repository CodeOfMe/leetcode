// 769. Max Chunks To Make Sorted
impl Solution {
    // 遍历维护已遍历最大值 max_seen 与计数 total_seen，
    // 当 max_seen == total_seen-1 时说明左侧正好是 0..max_seen，可切一个有序块。
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let mut max_seen: i32 = 0;
        let mut total_seen: i32 = 0;
        let mut res_count: i32 = 0;
        for &num in &arr {
            if num > max_seen {
                max_seen = num; // 更新已遍历中的最大值
            }
            total_seen += 1; // 已遍历元素计数
            if max_seen == total_seen - 1 {
                // 可以分割一个有序块
                res_count += 1;
            }
        }
        res_count // 可分块的数量
    }
}
