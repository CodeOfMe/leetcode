// 507. Perfect Number
impl Solution {
    pub fn check_perfect_number(num: i32) -> bool {
        // 只枚举到 sqrt(num)，成对累加因子 div 与 num/div；div>2 排除退化情况。
        let mut sm = 1i64;
        let mut div = 2i64;
        let n = num as i64;
        while div * div <= n {
            if n % div == 0 {
                sm += div + n / div;
            }
            div += 1;
        }
        sm == n && div > 2
    }
}
