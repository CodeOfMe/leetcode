// 168. Excel Sheet Column Title
impl Solution {
    // 将整数 n 转换为对应的 Excel 列标题（1->A, 26->Z, 27->AA ...）
    pub fn convert_to_title(mut n: i32) -> String {
        let mut result: Vec<char> = Vec::new();
        // 当 n 大于 0 时持续转换
        while n > 0 {
            if n % 26 == 0 {
                // n 模 26 等于 0，当前位为 'Z'
                result.push('Z');
                n = (n / 26) - 1;
            } else {
                // 否则计算当前字符
                result.push((b'A' - 1 + (n % 26) as u8) as char);
                n = n / 26;
            }
        }
        result.reverse(); // 反转得到正确列标题
        result.into_iter().collect()
    }
}
