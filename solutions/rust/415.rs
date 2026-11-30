// 415. Add Strings
impl Solution {
    // 从低位到高位逐位相加并处理进位，等价于 Python 把字符串当数值相加后转回字符串。
    pub fn add_strings(num1: String, num2: String) -> String {
        let a: Vec<u8> = num1.as_bytes().iter().rev().cloned().collect();
        let b: Vec<u8> = num2.as_bytes().iter().rev().cloned().collect();
        let mut res: Vec<u8> = Vec::new();
        let mut carry: u8 = 0;
        let n = a.len().max(b.len());
        for i in 0..n {
            let mut d = carry;
            if i < a.len() {
                d += a[i] - b'0';
            }
            if i < b.len() {
                d += b[i] - b'0';
            }
            res.push(b'0' + d % 10);
            carry = d / 10;
        }
        if carry > 0 {
            res.push(b'0' + carry);
        }
        res.reverse();
        String::from_utf8(res).unwrap()
    }
}
