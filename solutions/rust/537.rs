// 537. Complex Number Multiplication
impl Solution {
    // 解析形如 "2+3i" 的复数：去末尾 'i'，按 '+' 分割取实部与虚部（虚部可带负号）。
    fn parse(s: &str) -> (i32, i32) {
        let t = &s[..s.len() - 1];
        let pos = t.find('+').unwrap();
        let re: i32 = t[..pos].parse().unwrap();
        let im: i32 = t[pos + 1..].parse().unwrap();
        (re, im)
    }

    pub fn complex_number_multiply(num1: String, num2: String) -> String {
        let (ra, ia) = Self::parse(&num1);
        let (rb, ib) = Self::parse(&num2);
        let real = ra * rb - ia * ib;
        let imag = ra * ib + rb * ia;
        format!("{}+{}i", real, imag)
    }
}
