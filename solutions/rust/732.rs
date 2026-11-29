// 732. My Calendar Three
// 使用扫描线：start 权重 +1，end 权重 -1，排序后累加求最大重叠次数。
pub struct MyCalendarThree {
    // (时间, 权重) 的有序事件列表
    times: Vec<(i32, i32)>,
}

impl MyCalendarThree {
    pub fn new() -> Self {
        MyCalendarThree { times: Vec::new() }
    }

    pub fn book(&mut self, start: i32, end: i32) -> i32 {
        // 插入开始事件（权重 1）与结束事件（权重 -1）
        self.times.push((start, 1));
        self.times.push((end, -1));
        // 按时间排序，等价于 Python 的 bisect.insort
        self.times.sort_unstable();

        let mut res = 0;
        let mut cur = 0;
        for &(_, x) in &self.times {
            cur += x;
            if cur > res {
                res = cur;
            }
        }
        res
    }
}
