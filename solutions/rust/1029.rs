// 1029. Two City Scheduling
impl Solution {
    // 按 |A-B| 升序稳定排序（sort_by_key 是稳定排序，等价 Python 的 sort），
    // 再从差值最大的人开始贪心分配：去 A 更便宜且 A 未满，或 B 已满，则去 A。
    pub fn two_city_sched_cost(mut costs: Vec<Vec<i32>>) -> i32 {
        costs.sort_by_key(|c| (c[0] - c[1]).abs());

        let n = costs.len();
        let half = n / 2;
        let (mut a, mut b, mut total) = (0, 0, 0);
        for i in (0..n).rev() {
            // 反向遍历：优先处理差值大的
            let (c1, c2) = (costs[i][0], costs[i][1]);
            if (c1 <= c2 && a < half) || b >= half {
                total += c1;
                a += 1;
            } else {
                total += c2;
                b += 1;
            }
        }
        total
    }
}
