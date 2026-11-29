// 390. Elimination Game
impl Solution {
    // 数学模拟：head 为剩余序列首项，left 表示本轮从左删，step 为公差
    pub fn last_remaining(n: i32) -> i32 {
        let mut head = 1i32;
        let mut left = 1i32;
        let mut step = 1i32;
        let mut remaining = n;
        while remaining > 1 {
            if left == 1 || remaining % 2 == 1 {
                head += step; // 前进 step 步
            }
            left = 1 - left; // 翻转方向
            step *= 2;       // 步长翻倍
            remaining /= 2;  // 剩余减半
        }
        head
    }
}
