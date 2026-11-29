// 1071. Greatest Common Divisor of Strings
impl Solution {
    // 寻找两个字符串最大公约数的函数（忠实还原 Python 的递归逻辑）
    pub fn gcd_of_strings(str1: String, str2: String) -> String {
        if str1.len() == str2.len() {
            // 长度相同：返回两者中相等的那个或空字符串
            return if str1 == str2 { str1 } else { String::new() };
        }
        let (mut a, mut b) = (str1, str2);
        // 若 str1 比 str2 长，交换两者位置以便处理
        if a.len() > b.len() {
            std::mem::swap(&mut a, &mut b);
        }
        // 检查前缀是否匹配，递归处理剩余部分；不匹配返回空字符串
        if a.starts_with(&b) {
            return Self::gcd_of_strings(a[b.len()..].to_string(), b);
        }
        String::new()
    }
}
