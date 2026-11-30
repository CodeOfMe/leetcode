// 56. Merge Intervals
impl Solution {
    // 按起点排序后线性合并重叠区间
    pub fn merge(mut intervals: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        if intervals.is_empty() {
            return vec![];
        }

        // 按起点排序
        intervals.sort_by_key(|a| a[0]);

        let mut res: Vec<Vec<i32>> = Vec::new();
        for interval in intervals {
            if res.is_empty() || res.last().unwrap()[1] < interval[0] {
                res.push(interval); // 结果为空或与上一个不重叠
            } else {
                // 重叠，与上一个合并
                let last = res.last_mut().unwrap();
                last[1] = last[1].max(interval[1]);
            }
        }
        res
    }

    // 57. Insert Interval：插入新区间后复用 merge 逻辑
    pub fn insert(mut intervals: Vec<Vec<i32>>, new_interval: Vec<i32>) -> Vec<Vec<i32>> {
        intervals.push(new_interval);
        Self::merge(intervals)
    }
}
