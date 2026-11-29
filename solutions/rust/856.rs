// 856. Score of Parentheses
impl Solution {
    // 栈解法：遇左括号压 0，遇右括号弹栈计算子式分数
    pub fn score_of_parentheses(s: String) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        let mut res = 0;
        for c in s.chars() {
            if c == '(' {
                stack.push(0); // 对应其右括号的分值先设 0
            } else {
                // add = 2 * pop or 1（pop 为 0 时取 1）
                let mut add = 2 * stack.pop().unwrap();
                if add == 0 {
                    add = 1;
                }
                if let Some(last) = stack.last_mut() {
                    *last += add;
                } else {
                    res += add;
                }
            }
        }
        res
    }
}
