// 405. Convert a Number to Hexadecimal
impl Solution {
    // 将给定的整数转换为16进制字符串
    pub fn to_hex(num: i32) -> String {
        if num == 0 {
            return "0".to_string();
        }
        // 用于映射16进制字符
        let mp = "0123456789abcdef";
        let mut ans = String::new();
        // 用无符号 32 位表示等价于补码，正确处理负数
        let mut n = num as u32;
        // 处理8次循环，i32 最多用8个16进制位表示
        for _ in 0..8 {
            let c = mp.as_bytes()[(n & 15) as usize]; // 取最低四位进行转换
            let mut s = String::new();
            s.push(c as char);
            s.push_str(&ans); // 将当前字符加入结果字符串的开头
            ans = s;
            n >>= 4; // 向右移动4位，处理下一位
        }
        // 移除前导零
        ans.trim_start_matches('0').to_string()
    }
}
