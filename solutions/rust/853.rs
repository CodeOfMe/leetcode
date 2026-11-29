// 853. Car Fleet
impl Solution {
    // 按位置排序后从最靠近 target 的车开始统计车队数量
    pub fn car_fleet(target: i32, position: Vec<i32>, speed: Vec<i32>) -> i32 {
        let n = position.len();
        if n == 0 {
            return 0;
        }
        // pos -> vel，对应 Python 的字典 s
        let mut s: std::collections::HashMap<i32, i32> = std::collections::HashMap::new();
        for i in 0..n {
            s.insert(position[i], speed[i]);
        }
        let mut pos = position.clone();
        pos.sort_unstable();

        let mut res = 0;
        // 从最靠近 target 的车开始，若后车能追上前车则并入同一车队
        let mut stack: Vec<i32> = pos;
        while let Some(cur) = stack.pop() {
            res += 1;
            while let Some(&back) = stack.last() {
                let lhs = (s[&back] - s[&cur]) as f64 * (target - cur) as f64 / s[&cur] as f64;
                if lhs >= (cur - back) as f64 {
                    stack.pop();
                } else {
                    break;
                }
            }
        }
        res
    }
}
