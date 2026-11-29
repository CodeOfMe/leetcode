// 1096. Brace Expansion II
use std::collections::BTreeSet;

impl Solution {
    pub fn brace_expansion_ii(expression: String) -> Vec<String> {
        // 栈保存外层的 res / cur，cur 表示当前逗号分隔片段拼出的集合
        let mut stack: Vec<Vec<String>> = Vec::new();
        let mut res: Vec<String> = Vec::new();
        let mut cur: Vec<String> = Vec::new();

        for v in expression.chars() {
            if v.is_ascii_alphabetic() {
                // 字母：把当前字符拼接到每个已有子集；cur 为空时基是 ['']
                let base: Vec<String> = if cur.is_empty() {
                    vec![String::new()]
                } else {
                    cur
                };
                cur = base.into_iter().map(|c| format!("{}{}", c, v)).collect();
            } else if v == '{' {
                // 左括号：保存外层 res 与 cur，进入新作用域
                stack.push(res);
                stack.push(cur);
                res = Vec::new();
                cur = Vec::new();
            } else if v == '}' {
                // 右括号：用前缀 pre 拼接 (res + cur)，恢复外层 res
                let pre = stack.pop().unwrap();
                let pre_res = stack.pop().unwrap();
                let combined: Vec<String> = res.into_iter().chain(cur.into_iter()).collect();
                let prefixes: Vec<String> = if pre.is_empty() {
                    vec![String::new()]
                } else {
                    pre
                };
                let mut new_cur = Vec::new();
                for c in &combined {
                    for p in &prefixes {
                        new_cur.push(format!("{}{}", p, c));
                    }
                }
                cur = new_cur;
                res = pre_res;
            } else if v == ',' {
                // 逗号：当前片段并入结果集
                res.extend(cur);
                cur = Vec::new();
            }
        }

        // sorted(set(res + cur))：BTreeSet 天然排序且去重
        let mut set: BTreeSet<String> = BTreeSet::new();
        for s in res.into_iter().chain(cur.into_iter()) {
            set.insert(s);
        }
        set.into_iter().collect()
    }
}
