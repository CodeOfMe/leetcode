// 436. 寻找右区间
// 记录(起点,原索引)按起点排序，对每个区间二分查找右区间
impl Solution {
    // 在按起点排序的数组 [l, r] 内二分查找第一个起点 >= x 的位置，返回原索引
    fn binary_search(sorted: &Vec<(i32, i32)>, mut l: i32, mut r: i32, x: i32) -> i32 {
        let mut found = -1;
        while l <= r {
            let mid = (l + r) / 2;
            if sorted[mid as usize].0 >= x {
                r = mid - 1;
                found = mid;
            } else {
                l = mid + 1;
            }
        }
        if found == -1 { -1 } else { sorted[found as usize].1 }
    }

    pub fn find_right_interval(intervals: Vec<Vec<i32>>) -> Vec<i32> {
        let n = intervals.len();
        let mut res = vec![0; n];
        let mut sorted: Vec<(i32, i32)> =
            intervals.iter().enumerate().map(|(i, iv)| (iv[0], i as i32)).collect();
        sorted.sort_by_key(|p| p.0);
        for i in 0..n {
            let x = intervals[sorted[i].1 as usize][1]; // 当前区间终点
            res[sorted[i].1 as usize] =
                Self::binary_search(&sorted, (i + 1) as i32, n as i32 - 1, x);
        }
        res
    }
}
