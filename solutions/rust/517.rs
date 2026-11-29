// 517. Super Washing Machines
impl Solution {
    // 求使所有机器水量相等的最小移动次数。
    // target 为目标均值；若总量不能被机器数整除则无解返回 -1。
    // 对每台机器 i：l 为左侧需要移出的水量，r 为右侧需要移出的水量，
    // 答案取 max(res, l+r, l, r)。
    pub fn find_min_moves(machines: Vec<i32>) -> i32 {
        let n = machines.len();
        let total: i64 = machines.iter().map(|&x| x as i64).sum();
        let target = total / n as i64; // 机器水量非负，整除与 Python // 一致

        // 检查总量能否被机器数整除
        if target * n as i64 != total {
            return -1;
        }

        let mut sm: i64 = 0;
        let mut res: i64 = 0;
        for i in 0..n {
            let l = target * i as i64 - sm;
            sm = sm + machines[i] as i64;
            let r = target * (n - i - 1) as i64 - total + sm;
            // 更新最小移动次数
            res = res.max(l + r).max(l).max(r);
        }
        res as i32
    }
}
