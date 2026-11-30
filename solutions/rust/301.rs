// 301. Remove Invalid Parentheses
use std::collections::HashSet;

impl Solution {
    // 与 Python 一致：用集合逐字符扩展并去重状态。
    // 状态 (构造串 st, 待删左 l, 待删右 r, 当前左括号数 lCur, 当前右括号 rCur)。
    pub fn remove_invalid_parentheses(s: String) -> Vec<String> {
        let mut l = 0i32;
        let mut r = 0i32;
        // 统计需要移除的左、右括号数量
        for c in s.chars() {
            if c != '(' && c != ')' {
                continue;
            }
            if c == '(' {
                l += 1;
            } else if l > 0 {
                l -= 1;
            } else {
                r += 1;
            }
        }
        // 状态元组 (st, l, r, lCur, rCur)
        let mut q: HashSet<(String, i32, i32, i32, i32)> = HashSet::new();
        q.insert((String::new(), l, r, 0, 0));
        for c in s.chars() {
            let mut new: HashSet<(String, i32, i32, i32, i32)> = HashSet::new();
            for (st, l, r, l_cur, r_cur) in q.into_iter() {
                if c == '(' {
                    new.insert((format!("{}(", st), l, r, l_cur + 1, r_cur));
                    if l > 0 {
                        new.insert((st.clone(), l - 1, r, l_cur, r_cur));
                    }
                } else if c == ')' {
                    if l_cur > 0 {
                        new.insert((format!("{})", st), l, r, l_cur - 1, r_cur));
                    } else {
                        new.insert((format!("{})", st), l, r, l_cur, r_cur + 1));
                    }
                    if r > 0 {
                        new.insert((st, l, r - 1, l_cur, r_cur));
                    }
                } else {
                    let mut ns = st;
                    ns.push(c);
                    new.insert((ns, l, r, l_cur, r_cur));
                }
            }
            q = new;
        }
        let mut ans: Vec<String> = q
            .into_iter()
            .filter(|(_, l, r, lc, rc)| *l == 0 && *r == 0 && *lc == 0 && *rc == 0)
            .map(|(st, _, _, _, _)| st)
            .collect();
        ans.sort();
        ans
    }
}
