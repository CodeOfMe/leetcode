// 150. 逆波兰表达式求值
impl Solution {
    pub fn eval_rpn(tokens: Vec<String>) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        for token in tokens {
            match token.as_str() {
                "+" | "-" | "*" | "/" => {
                    let num2 = stack.pop().unwrap();
                    let num1 = stack.pop().unwrap();
                    let last = match token.as_str() {
                        "+" => num1 + num2,
                        "-" => num1 - num2,
                        "*" => num1 * num2,
                        _ => num1 / num2, // 整数除法向零取整
                    };
                    stack.push(last);
                }
                _ => stack.push(token.parse::<i32>().unwrap()),
            }
        }
        stack[0]
    }
}
