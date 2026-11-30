// 668. Kth Smallest Number in Multiplication Table
impl Solution {
    // 二分查找确定乘法表中第 k 小的数
    pub fn kth_number(m: i32, n: i32, k: i32) -> i32 {
        let (mut l, mut r) = (1i32, m * n);
        while l < r {
            let mid = (l + r) / 2;
            // 统计 mid 在乘法表中不超过它的个数
            let mut cnt: i64 = 0;
            for i in 1..=m {
                cnt += (mid / i).min(n) as i64;
            }
            if cnt < k as i64 {
                l = mid + 1; // 总数不足 k，mid 太小
            } else {
                r = mid; // 否则收缩右边界
            }
        }
        l
    }
}
