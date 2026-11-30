// 32. Longest Valid Parentheses
impl Solution {
    pub fn longest_valid_parentheses(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        // 用栈存储索引：遇到右括号且栈顶是左括号则匹配出栈，否则入栈当前索引
        let mut stack: Vec<usize> = Vec::new();
        for i in 0..n {
            if bytes[i] == b')' && !stack.is_empty() && bytes[stack[stack.len() - 1]] == b'(' {
                stack.pop();
            } else {
                stack.push(i);
            }
        }
        // 添加哨兵 -1 和 len(s)，方便计算相邻索引间隔
        let mut full: Vec<i64> = Vec::with_capacity(stack.len() + 2);
        full.push(-1);
        for &x in &stack {
            full.push(x as i64);
        }
        full.push(n as i64);
        if full.len() > 2 {
            let mut mx = 0i64;
            for w in full.windows(2) {
                mx = mx.max(w[1] - w[0] - 1);
            }
            mx as i32
        } else {
            n as i32
        }
    }
}
