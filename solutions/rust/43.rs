// 43. Multiply Strings
impl Solution {
    pub fn multiply(num1: String, num2: String) -> String {
        // Python 版依赖任意精度整数。Rust 用逐位竖式乘法忠实还原乘积结果。
        let a = num1.as_bytes();
        let b = num2.as_bytes();
        let (len1, len2) = (a.len(), b.len());
        let mut digits = vec![0i32; len1 + len2]; // 结果位数不超过 len1 + len2
        for i in (0..len1).rev() {
            for j in (0..len2).rev() {
                let mul = (a[i] - b'0') as i32 * (b[j] - b'0') as i32;
                let p1 = i + j;
                let p2 = i + j + 1;
                let sum = mul + digits[p2];
                digits[p2] = sum % 10;
                digits[p1] += sum / 10;
            }
        }
        let mut k = 0usize;
        while k + 1 < len1 + len2 && digits[k] == 0 {
            k += 1; // 去掉前导零
        }
        let mut res = String::new();
        for i in k..len1 + len2 {
            res.push((digits[i] as u8 + b'0') as char);
        }
        res
    }
}
