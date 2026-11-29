// 921. Minimum Add to Make Parentheses Valid
impl Solution {
    pub fn min_add_to_make_valid(s: String) -> i32 {
        // r 记录需补右括号数，l 记录未匹配左括号数
        let (mut r, mut l) = (0i32, 0i32);
        for c in s.chars() {
            if c == '(' {
                l += 1; // 左括号入栈
            } else if l > 0 {
                l -= 1; // 栈不空可匹配
            } else {
                r += 1; // 栈空遇右括号需补
            }
        }
        r + l
    }
}
