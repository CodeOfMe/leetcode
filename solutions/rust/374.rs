// 374. Guess Number Higher or Lower

// guess 是评测方提供的 API：猜小返回 1，猜大返回 -1，猜中返回 0。
// 单文件归档里放占位实现，使文件能通过编译。
fn guess(num: i32) -> i32 { let _ = num; 0 }

impl Solution {
    // 二分查找，忠实还原 Python 逻辑（m 为最后一次猜测值）。
    pub fn guess_number(n: i32) -> i32 {
        let (mut l, mut r, mut g, mut m) = (1i64, n as i64, 1i32, 1i64);
        while g != 0 && l <= r {
            m = l + (r - l) / 2;
            g = guess(m as i32);
            if g == 1 {
                l = m + 1;
            } else {
                r = m;
            }
        }
        m as i32
    }
}
