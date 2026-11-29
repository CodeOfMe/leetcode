// 1190. Reverse Substrings Between Each Pair of Parentheses
impl Solution {
    // 用栈保存每层字符串片段；遇 ')' 弹出当前层翻转后拼回上一层
    pub fn reverse_parentheses(s: String) -> String {
        let mut stack: Vec<String> = vec![String::new()]; // 初始化栈，存当前层片段
        for c in s.chars() {
            if c == '(' {
                stack.push(String::new()); // 新的空层
            } else if c == ')' {
                let mut add = stack.pop().unwrap();
                add = add.chars().rev().collect(); // 翻转栈顶
                stack.last_mut().unwrap().push_str(&add); // 拼回上一层
            } else {
                stack.last_mut().unwrap().push(c); // 普通字符追加到当前层
            }
        }
        stack.pop().unwrap()
    }
}
