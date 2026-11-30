// 274. H-Index
impl Solution {
    pub fn h_index(mut citations: Vec<i32>) -> i32 {
        // 升序排序后，从左往右找第一个满足 len-i <= citations[i] 的位置
        citations.sort_unstable();
        let n = citations.len();
        for i in 0..n {
            if (n - i) as i32 <= citations[i] {
                return (n - i) as i32;
            }
        }
        0
    }
}
