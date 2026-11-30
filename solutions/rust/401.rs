// 401. Binary Watch
impl Solution {
    pub fn read_binary_watch(num: i32) -> Vec<String> {
        // 遍历小时 0..11 与分钟 0..59，统计二进制里 1 的个数之和等于 num 的组合
        let mut res = Vec::new();
        for h in 0..12i32 {
            for m in 0..60i32 {
                if h.count_ones() + m.count_ones() == num as u32 {
                    res.push(format!("{}:{:02}", h, m));
                }
            }
        }
        res
    }
}
