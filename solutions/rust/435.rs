// 435. 无重叠区间
// 按结束时间排序后贪心：重叠就移除，否则更新当前终点
impl Solution {
    pub fn erase_overlap_intervals(mut intervals: Vec<Vec<i32>>) -> i32 {
        intervals.sort_by_key(|iv| iv[1]);

        let mut res = 0;
        let mut curr = i64::MIN; // 负无穷，确保第一个区间被选中
        for iv in &intervals {
            if curr > iv[0] as i64 {
                res += 1; // 有重叠，增加移除数
            } else {
                curr = iv[1] as i64; // 更新当前终点
            }
        }
        res
    }
}
