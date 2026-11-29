// 1106. Parsing A Boolean Expression
impl Solution {
    pub fn parse_bool_expr(expression: String) -> bool {
        // 栈元素：布尔值或运算符字符（含 '('）
        enum Item {
            Val(bool),
            Op(char),
        }

        let mut stack: Vec<Item> = Vec::new();
        for c in expression.chars() {
            if c == ')' {
                // 收集括号内的布尔值直到 '('，再弹出运算符计算
                let mut cache: Vec<bool> = Vec::new();
                loop {
                    match stack.pop() {
                        Some(Item::Op('(')) => break,
                        Some(Item::Val(b)) => cache.push(b),
                        _ => {}
                    }
                }
                let cur = match stack.pop() {
                    Some(Item::Op(op)) => op,
                    _ => unreachable!(),
                };
                let result = match cur {
                    '&' => cache.iter().all(|&x| x),
                    '|' => cache.iter().any(|&x| x),
                    _ => !cache.pop().unwrap(), // '!'
                };
                stack.push(Item::Val(result));
            } else if c != ',' {
                // 't'/'f' 转布尔，其余作为运算符或 '(' 压栈
                if c == 't' {
                    stack.push(Item::Val(true));
                } else if c == 'f' {
                    stack.push(Item::Val(false));
                } else {
                    stack.push(Item::Op(c));
                }
            }
        }

        match stack.pop() {
            Some(Item::Val(b)) => b,
            _ => unreachable!(),
        }
    }
}
