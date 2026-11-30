// 385. Mini Parser

// 单文件归档里自行定义最小 NestedInteger（LeetCode 评测方原本提供）。
#[derive(Debug, PartialEq)]
pub enum NestedInteger {
    Int(i32),
    List(Vec<NestedInteger>),
}

impl Solution {
    // 栈式解析。子列表在自身 ']' 收尾时挂到父级（嵌套保证顺序与 Python 一致）。
    pub fn deserialize(s: String) -> NestedInteger {
        let mut stack: Vec<Vec<NestedInteger>> = Vec::new();
        let mut num = String::new();
        let mut has_num = false;
        let mut last: Option<NestedInteger> = None;
        for c in s.chars() {
            if c.is_ascii_digit() || c == '-' {
                num.push(c);
                has_num = true;
            } else if c == ',' && has_num {
                if let Some(top) = stack.last_mut() {
                    top.push(NestedInteger::Int(num.parse().unwrap()));
                }
                num.clear();
                has_num = false;
            } else if c == '[' {
                stack.push(Vec::new());
            } else if c == ']' {
                if has_num {
                    if let Some(top) = stack.last_mut() {
                        top.push(NestedInteger::Int(num.parse().unwrap()));
                    }
                    num.clear();
                    has_num = false;
                }
                let completed = NestedInteger::List(stack.pop().unwrap());
                if let Some(top) = stack.last_mut() {
                    top.push(completed);
                } else {
                    last = Some(completed);
                }
            }
        }
        last.unwrap_or(NestedInteger::Int(num.parse().unwrap()))
    }
}
