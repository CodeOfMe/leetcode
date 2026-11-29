// 1017. Convert to Base -2
impl Solution {
    // 负二进制转换：反复对 -2 做带余除法（Python divmod 语义），
    // 余数为负时调整 n+=1, rem+=2。
    pub fn base_neg2(mut n: i32) -> String {
        let mut bits: Vec<u8> = Vec::new();
        while n != 0 {
            let mut q = n / -2;
            let mut rem = n - q * -2; // Rust 截断除法，rem 符号随被除数
            if rem < 0 {
                q += 1;
                rem += 2;
            }
            bits.push(b'0' + rem as u8);
            n = q;
        }
        if bits.is_empty() {
            return "0".to_string();
        }
        bits.reverse();
        String::from_utf8(bits).unwrap()
    }
}
