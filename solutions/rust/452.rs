// 452. Minimum Number of Arrows to Burst Balloons
impl Solution {
    // 按区间结束位置排序，贪心：起点大于当前箭位置则加一支箭
    pub fn find_min_arrow_shots(mut points: Vec<Vec<i32>>) -> i32 {
        points.sort_by_key(|p| p[1]);
        if points.is_empty() {
            return 0;
        }
        let mut res = 1;
        let mut curr = points[0][1];
        for p in &points {
            if p[0] > curr {
                res += 1;
                curr = p[1];
            }
        }
        res
    }
}
