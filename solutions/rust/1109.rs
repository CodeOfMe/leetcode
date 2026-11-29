// 1109. Corporate Flight Bookings
impl Solution {
    pub fn corp_flight_bookings(bookings: Vec<Vec<i32>>, n: i32) -> Vec<i32> {
        // 差分事件：起点 first-1 处 +seats，终点 last 处 -seats
        let mut events: Vec<(i32, i32)> = Vec::new();
        for b in &bookings {
            let (first, last, seats) = (b[0], b[1], b[2]);
            events.push((first - 1, seats));
            events.push((last, -seats));
        }
        events.sort();

        let mut res = vec![0i32; n as usize];
        let mut i = 0usize;
        let mut cur = 0i32;
        for (pos, delta) in events {
            let pos = pos as usize;
            // 填充到当前事件位置
            while i < pos {
                res[i] = cur;
                i += 1;
            }
            cur += delta;
        }
        res
    }
}
