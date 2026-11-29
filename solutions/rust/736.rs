// 736. Parse Lisp Expression
use std::collections::HashMap;

impl Solution {
    pub fn evaluate(expression: String) -> i32 {
        // 初始化作用域栈与表达式项栈，根节点默认为 "root"
        let mut scopes: Vec<HashMap<String, String>> = vec![HashMap::new()];
        let mut items: Vec<Vec<String>> = vec![vec!["root".to_string()]];

        // 把右括号单独隔开再按空白切分
        let normalized = expression.replace(")", " )");
        for token in normalized.split_whitespace() {
            let mut item = token.to_string();

            if item.starts_with('(') {
                // 新的表达式块
                let op = item[1..].to_string();
                items.push(vec![op.clone()]);
                if op == "let" {
                    // let 新建作用域，继承外层
                    scopes.push(scopes.last().unwrap().clone());
                }
                continue;
            } else if item == ")" {
                // 结束一个表达式块并求值
                let top = items.last().unwrap().clone();
                if top[0] == "add" {
                    let a: i32 = top[1].parse().unwrap();
                    let b: i32 = top[top.len() - 1].parse().unwrap();
                    item = (a + b).to_string();
                } else if top[0] == "mult" {
                    let a: i32 = top[1].parse().unwrap();
                    let b: i32 = top[top.len() - 1].parse().unwrap();
                    item = (a * b).to_string();
                } else {
                    // let：取最后一个值并弹出作用域
                    item = top[top.len() - 1].clone();
                    if let Some(v) = scopes.last().unwrap().get(&item) {
                        item = v.clone();
                    }
                    scopes.pop();
                }
                items.pop();
            }

            // 若变量在作用域中则做值替换
            if scopes.last().unwrap().contains_key(&item) {
                let last = items.last().unwrap();
                if last[0] != "let" || last.len() % 2 == 0 {
                    item = scopes.last().unwrap().get(&item).unwrap().clone();
                }
            }

            // 处理 let：变量名 -> 值
            {
                let last = items.last().unwrap();
                if last[0] == "let" && is_number(&item) {
                    let key = last[last.len() - 1].clone();
                    scopes
                        .last_mut()
                        .unwrap()
                        .insert(key, item.clone());
                }
            }

            // 将当前项追加到当前表达式末尾
            items.last_mut().unwrap().push(item);
        }

        let last = items.last().unwrap();
        last[last.len() - 1].parse::<i32>().unwrap()
    }
}

// 判断是否为整数（可带负号），对应 Python 的 item.lstrip("-").isdigit()
fn is_number(s: &str) -> bool {
    let t = s.trim_start_matches('-');
    !t.is_empty() && t.chars().all(|c| c.is_ascii_digit())
}
