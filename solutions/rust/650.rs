// 650. 只有两个键的键盘
impl Solution {
    // 贪心模拟：cur 为当前 'A' 数量，copy 为剪贴板数量，steps 为操作数
    pub fn min_steps(n: i32) -> i32 {
        let mut cur = 1i32;
        let mut copy = 0i32;
        let mut steps = 0i32;
        while cur != n {
            if copy < cur && (n - cur) % cur == 0 {
                copy = cur; // 执行复制
            } else {
                cur += copy; // 执行粘贴
            }
            steps += 1;
        }
        steps
    }
}
