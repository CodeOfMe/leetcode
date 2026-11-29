// 1185. Day of the Week
impl Solution {
    // 用 Sakamoto 算法计算星期，对应 Python 的 date(...).strftime("%A")
    pub fn day_of_the_week(day: i32, month: i32, year: i32) -> String {
        let names = ["Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"];
        let t = [0, 3, 2, 5, 0, 3, 5, 6, 1, 4, 6, 4];
        let mut y = year;
        if month < 3 {
            y -= 1;
        }
        let w = (y + y / 4 - y / 100 + y / 400 + t[(month - 1) as usize] + day) % 7;
        names[w as usize].to_string()
    }
}
