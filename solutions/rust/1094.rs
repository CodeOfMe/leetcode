// 1094. Car Pooling
impl Solution {
    // 事件 (time, passenger_change)。Python 用最小堆按 (time, change) 弹出；
    // 这里把所有事件按 (time, change) 升序排序，等价于堆的弹出顺序。
    pub fn car_pooling(trips: Vec<Vec<i32>>, capacity: i32) -> bool {
        let mut events: Vec<(i32, i32)> = Vec::new(); // (time, change)
        // 遍历每个行程，按上下车时间加入事件
        for t in trips.iter() {
            let (a, b, c) = (t[0], t[1], t[2]);
            events.push((b, a));  // 上车站点
            events.push((c, -a)); // 下车站点（负数表示下车乘客）
        }
        events.sort();

        let mut cur = 0; // 当前载客量
        // 遍历事件，处理每个事件
        for &(_, change) in events.iter() {
            cur += change;
            if cur > capacity {
                return false; // 超过容量限制
            }
        }
        true // 全程未超出载客量
    }
}
