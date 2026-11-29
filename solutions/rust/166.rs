// 166. Fraction to Recurring Decimal
use std::collections::HashMap;

impl Solution {
    // 将分数转换为小数形式。用 i64 防止 INT_MIN 取绝对值/相乘溢出（Python 用任意精度）。
    pub fn fraction_to_decimal(numerator: i32, denominator: i32) -> String {
        let mut n = numerator as i64;
        let mut d = denominator as i64;
        let mut res: Vec<char> = Vec::new();

        // 根据符号决定是否需要负号（用异或判断，避免 n*d 溢出）
        if (n < 0) != (d < 0) {
            res.push('-');
        }
        if n < 0 {
            n = -n;
        }
        if d < 0 {
            d = -d;
        }

        // 整数部分
        for c in (n / d).to_string().chars() {
            res.push(c);
        }
        n %= d;
        if n == 0 {
            return res.into_iter().collect();
        }

        // 小数部分
        res.push('.');

        // 记录出现循环的余数及其在 res 中的位置（对应 Python 的 dict）
        let mut mp: HashMap<i64, usize> = HashMap::new();
        mp.insert(n, res.len());
        while n != 0 {
            n *= 10;
            res.push((b'0' + (n / d) as u8) as char);
            n %= d;
            if let Some(&pos) = mp.get(&n) {
                // 再次出现相同余数，进入循环：在 pos 处插入 '('，末尾加 ')'
                res.insert(pos, '(');
                res.push(')');
                break;
            }
            mp.insert(n, res.len());
        }
        res.into_iter().collect()
    }
}
