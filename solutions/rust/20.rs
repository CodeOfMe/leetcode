// 20. Valid Parentheses
impl Solution {
    // 用栈：左括号入栈，右括号检查栈顶是否匹配（忠实还原 Python）
    pub fn is_valid(s: String) -> bool {
        let lefts: &[u8] = b"([{";
        let rights: &[u8] = b")]}";
        let mut stack: Vec<u8> = Vec::new();
        for &c in s.as_bytes() {
            if let Some(_) = lefts.iter().position(|&x| x == c) {
                stack.push(c);
            } else {
                let ri = rights.iter().position(|&x| x == c);
                let popped = match stack.pop() { Some(p) => p, None => return false };
                let pl = lefts.iter().position(|&x| x == popped);
                if pl != ri { return false; }
            }
        }
        stack.is_empty()
    }
}
