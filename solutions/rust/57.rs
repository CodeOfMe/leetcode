// 57. Insert Interval
impl Solution {
    pub fn insert(intervals: Vec<Vec<i32>>, new_interval: Vec<i32>) -> Vec<Vec<i32>> {
        // 先收集完全在左侧的区间，再合并重叠区间，最后拼接右侧
        let mut res: Vec<Vec<i32>> = Vec::new();
        let n = intervals.len();
        let mut i = 0usize;
        let mut nl = new_interval[0];
        let mut nr = new_interval[1];
        while i < n {
            let it = &intervals[i];
            if nr < it[0] {
                break;
            } else if it[1] < nl {
                res.push(vec![it[0], it[1]]);
            } else {
                nl = nl.min(it[0]);
                nr = nr.max(it[1]);
            }
            i += 1;
        }
        res.push(vec![nl, nr]);
        while i < n {
            res.push(vec![intervals[i][0], intervals[i][1]]);
            i += 1;
        }
        res
    }
}
