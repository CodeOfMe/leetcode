// 1111. Maximum Nesting Depth of Two Valid Parentheses Strings
impl Solution {
    pub fn max_depth_after_split(seq: String) -> Vec<i32> {
        // stack 用正负索引交替标记，使相邻两层括号分配到不同子序列
        let mut stack: Vec<i32> = Vec::new();
        let mut res = vec![0i32; seq.len()];

        for (i, c) in seq.chars().enumerate() {
            let i = i as i32;
            if c == '(' {
                stack.push(if stack.is_empty() || stack[stack.len() - 1] < 0 { i } else { -i });
            } else {
                let ind = stack.pop().unwrap();
                if ind >= 0 {
                    res[i as usize] = 1;
                    res[ind as usize] = 1;
                }
            }
        }
        res
    }
}
