// 400. Nth Digit of a Number
impl Solution {
    pub fn find_nth_digit(n: i32) -> i32 {
        // 按位数分组逐组减去，定位目标数字所在区间，再取出对应位上的字符
        let mut start: i64 = 1;
        let mut size: i64 = 1;
        let mut step: i64 = 9;
        let mut nn: i64 = n as i64;
        while nn > size * step {
            nn -= size * step;
            size += 1;
            step *= 10;
            start *= 10;
        }
        let num = start + (nn - 1) / size; // 目标数字本身
        let idx = ((nn - 1) % size) as usize; // 在该数字字符串里的下标
        let s = num.to_string();
        (s.as_bytes()[idx] - b'0') as i32
    }
}
