// 394. Decode String
impl Solution {
    // 解码字符串的实现。使用栈来帮助处理嵌套的括号结构。
    pub fn decode_string(s: String) -> String {
        let mut stack: Vec<(String, i32)> = Vec::new(); // 存 (string, num) 对
        let mut num: i32 = 0;
        let mut string = String::new();
        for c in s.chars() {
            // 遇到左括号时，将当前累积的数和字符串压入栈中，并重置它们
            if c == '[' {
                stack.push((string.clone(), num));
                num = 0;
                string = String::new();
            }
            // 遇到右括号时，从栈中弹出上一个数和字符串，并更新当前的解码结果
            else if c == ']' {
                let (pre_string, pre_num) = stack.pop().unwrap();
                let cur = string.clone();
                string = pre_string;
                for _ in 0..pre_num {
                    string.push_str(&cur);
                }
            }
            // 当前字符是数字时，构建数字
            else if c.is_ascii_digit() {
                num = num * 10 + (c as i32 - '0' as i32);
            }
            // 其他情况下直接拼接当前字符
            else {
                string.push(c);
            }
        }
        string
    }
}
