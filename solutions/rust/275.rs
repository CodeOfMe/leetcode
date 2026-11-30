// 275. H-Index II
impl Solution {
    pub fn h_index(citations: Vec<i32>) -> i32 {
        // 已排序数组，二分查找最大 h 指数
        let n = citations.len() as i32;
        let (mut l, mut r, mut res) = (0i32, n - 1, 0i32);
        while l <= r {
            let mid = (l + r) / 2;
            // 检查 mid 位置是否满足 h 指数条件
            if n - mid <= citations[mid as usize] {
                res = n - mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        res
    }
}
