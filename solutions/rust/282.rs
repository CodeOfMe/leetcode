// 282. Expression Add Operators
use std::collections::HashSet;

impl Solution {
    pub fn add_operators(num: String, target: i32) -> Vec<String> {
        // 每个表达式串 s 唯一确定 (val,cur,coeff)，从同一前缀扩展的子串互不相同，
        // 用 HashSet 封装 State 忠实还原 Python 的状态集合去重。逐字符 BFS，最终取 val==target。
        #[derive(Hash, PartialEq, Eq, Clone)]
        struct State {
            s: String,
            val: i64,
            cur: i64,
            coeff: i64,
        }

        let mut q: HashSet<State> = HashSet::new();
        q.insert(State { s: String::new(), val: 0, cur: 0, coeff: 1 });

        for (i, chb) in num.chars().enumerate() {
            let c = (chb as u8 - b'0') as i64;
            let mut new_q: HashSet<State> = HashSet::new();
            for st in &q {
                let s = st.s.clone();
                let (val, cur, coeff) = (st.val, st.cur, st.coeff);
                if i > 0 {
                    new_q.insert(State { s: format!("{}+{}", s, chb), val: val + c, cur: c, coeff: 1 });
                    new_q.insert(State { s: format!("{}-{}", s, chb), val: val - c, cur: c, coeff: -1 });
                    new_q.insert(State { s: format!("{}*{}", s, chb), val: val + cur * coeff * (c - 1), cur: c, coeff: cur * coeff });
                }
                // 处理前导零
                if !s.is_empty() && s.as_bytes()[s.len() - 1] == b'0' && cur == 0 {
                    continue;
                }
                let pre = cur;
                let nc = cur * 10 + c;
                new_q.insert(State { s: format!("{}{}", s, chb), val: val + coeff * (nc - pre), cur: nc, coeff });
            }
            q = new_q;
        }

        let mut res: Vec<String> = q.into_iter().filter(|st| st.val == target as i64).map(|st| st.s).collect();
        res.sort();
        res
    }
}
