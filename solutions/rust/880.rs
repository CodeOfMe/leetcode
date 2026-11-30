// 880. Decoded String at Index
impl Solution {
    // 解码字符串 S 中的第 K 个字符。
    // 维护编码串前缀解码后的总长度 l，一旦 l >= K 就回溯：
    // 先弹出末尾的数字（把 l 除回去），再 K %= l 定位到当前段内的位置；
    // 若 K 归零则栈顶字母即答案，否则弹掉该字母并把 l 减 1。
    pub fn decode_at_index(s: String, k: i32) -> String {
        let mut l: i64 = 0;
        let mut k: i64 = k as i64;
        let mut stack: Vec<char> = Vec::new();
        for c in s.chars() {
            if c.is_ascii_digit() {
                l = l * (c as i64 - '0' as i64); // 数字：扩展当前总长度
            } else {
                l += 1; // 字母：长度加 1
            }
            stack.push(c);
            while l >= k {
                // 弹出末尾的数字，把长度除回去
                while let Some(&top) = stack.last() {
                    if top.is_ascii_digit() {
                        l /= top as i64 - '0' as i64;
                        stack.pop();
                    } else {
                        break;
                    }
                }
                k %= l;
                if k == 0 {
                    // 栈顶字母即答案
                    return stack.last().unwrap().to_string();
                }
                l -= 1;
                stack.pop(); // 弹掉该字母
            }
        }
        String::new()
    }
}
