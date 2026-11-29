// 67. Add Binary
impl Solution {
    pub fn add_binary(a: String, b: String) -> String {
        // 从右往左逐位相加并记录进位
        let av = a.as_bytes();
        let bv = b.as_bytes();
        let (mut i, mut j, mut carry) = (av.len() as isize - 1, bv.len() as isize - 1, 0i32);
        let mut res: Vec<u8> = Vec::new();
        while i >= 0 || j >= 0 || carry > 0 {
            let x = if i >= 0 { (av[i as usize] - b'0') as i32 } else { 0 };
            let y = if j >= 0 { (bv[j as usize] - b'0') as i32 } else { 0 };
            let s = x + y + carry;
            res.push(b'0' + (s % 2) as u8);
            carry = s / 2;
            i -= 1;
            j -= 1;
        }
        res.reverse();
        String::from_utf8(res).unwrap()
    }
}
