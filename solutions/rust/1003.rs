// 1003. Check If Word Is Valid After Substitutions
impl Solution {
    pub fn is_valid(s: String) -> bool {
        // 栈模拟：判断字符串 S 是否由合法的 "abc" 子串组成
        let mut stack: Vec<u8> = Vec::new();
        for &ch in s.as_bytes() {
            if ch == b'c' {
                // 检查栈顶两个元素是否为 'a' 和 'b'
                let n = stack.len();
                if n < 2 || stack[n - 2] != b'a' || stack[n - 1] != b'b' {
                    return false;
                }
                stack.truncate(n - 2); // 弹出栈顶的 'b' 和 'a'
            } else {
                stack.push(ch); // 其他字符直接入栈
            }
        }
        stack.is_empty() // 栈为空则表示所有合法子串匹配成功
    }
}
