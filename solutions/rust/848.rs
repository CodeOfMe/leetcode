// 848. Shifting Letters
impl Solution {
    pub fn shifting_letters(s: String, shifts: Vec<i32>) -> String {
        // sm 为从当前位置起的累积偏移量
        let mut sm: i64 = 0;
        for &x in &shifts {
            sm += (x as i64) % 26;
        }
        sm %= 26;

        let bytes = s.as_bytes();
        let mut res: Vec<u8> = Vec::with_capacity(bytes.len());
        for i in 0..bytes.len() {
            // Rust 的 % 对负数结果可为负，这里归一化成非负（对齐 Python）
            let m = ((sm % 26) + 26) % 26;
            let mut move_ = bytes[i] as i64 + m;
            if move_ > 122 {
                move_ -= 26;
            }
            res.push(move_ as u8);
            sm -= shifts[i] as i64;
        }
        String::from_utf8(res).unwrap()
    }
}
