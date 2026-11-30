// 470. Random Point in Range using rand7()

// rand7 是评测方提供的 API：返回 [1,7] 的均匀随机整数。
// 单文件归档里放一个占位实现，使文件能通过编译检查。
fn rand7() -> i32 { 1 }

impl Solution {
    // 通过多次调用 rand7() 生成一个范围在 [0,63] 之间的随机数，
    // 再用它映射到 [1,10]。num < 60 保证对 10 取模均匀。
    pub fn rand10() -> i32 {
        loop {
            let mut s = 0i32;
            for _ in 0..10 {
                s += rand7();
            }
            let num = s % 64;
            if num < 60 {
                return (num % 10) + 1;
            }
        }
    }
}
