// 1137. The N-th Tribonacci Number
impl Solution {
    pub fn tribonacci(n: i32) -> i32 {
        let (mut t0, mut t1, mut t2) = (0i32, 1i32, 1i32); // 前三个 tribonacci 数
        for _ in 0..n {
            let nt = t0 + t1 + t2;
            t0 = t1; t1 = t2; t2 = nt;
        }
        t0
    }
}
