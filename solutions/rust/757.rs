// 757. Set Intersection Size At Least Two
impl Solution {
    pub fn intersection_size_two(mut intervals: Vec<Vec<i32>>) -> i32 {
        // 按区间结束位置升序排序，贪心维护已选整数集合 solution（升序）
        intervals.sort_by(|a, b| a[1].cmp(&b[1]).then(a[0].cmp(&b[0])));
        let mut solution: Vec<i32> = Vec::new();
        for iv in &intervals {
            let (start, end) = (iv[0], iv[1]);
            let n = solution.len();
            if n == 0 || solution[n - 1] < start {
                // 区间内一个已选数都没有：补两个
                solution.push(end - 1);
                solution.push(end);
            } else if solution[n - 2] < start {
                // 只有一个已选数落在区间内：再补一个
                solution.push(end);
            }
        }
        solution.len() as i32
    }
}
