// 770. Basic Calculator IV
use std::collections::HashMap;

// 项 Term: 变量名列表(升序) + 系数。多项式是有序项序列(长度降序、同长字典序升序)。
type Term = (Vec<String>, i32);
type Poly = Vec<Term>;

impl Solution {
    fn before(a: &[String], b: &[String]) -> bool {
        if a.len() > b.len() {
            return true;
        }
        if a.len() < b.len() {
            return false;
        }
        a < b
    }

    fn add(p: &Poly, q: &Poly) -> Poly {
        let mut r: Poly = Vec::new();
        let (mut i, mut j) = (0usize, 0usize);
        while i < p.len() && j < q.len() {
            if p[i].0 == q[j].0 {
                if p[i].1 + q[j].1 != 0 {
                    r.push((p[i].0.clone(), p[i].1 + q[j].1));
                }
                i += 1;
                j += 1;
            } else if Self::before(&p[i].0, &q[j].0) {
                r.push(p[i].clone());
                i += 1;
            } else {
                r.push(q[j].clone());
                j += 1;
            }
        }
        r.extend_from_slice(&p[i..]);
        r.extend_from_slice(&q[j..]);
        r
    }

    fn neg(p: &Poly) -> Poly {
        p.iter().map(|(v, c)| (v.clone(), -c)).collect()
    }

    fn sub(p: &Poly, q: &Poly) -> Poly {
        let n = Self::neg(q);
        Self::add(p, &n)
    }

    fn mult(p: &Poly, q: &Poly) -> Poly {
        let mut r: Poly = Vec::new();
        for (v1, c1) in p {
            for (v2, c2) in q {
                let mut v = v1.clone();
                v.extend(v2.iter().cloned());
                v.sort();
                let one: Poly = vec![(v, c1 * c2)];
                r = Self::add(&r, &one);
            }
        }
        r
    }

    fn prec(c: &str) -> i32 {
        if c == ")" {
            return 0;
        }
        if c == "+" || c == "-" {
            return 1;
        }
        2
    }
}

struct Calc770 {
    d: HashMap<String, i32>,
    ts: Vec<String>,
    idx: usize,
}

impl Calc770 {
    fn expr(&mut self, p: i32) -> Poly {
        let mut v: Poly = Vec::new();
        let t0 = self.ts[self.idx].clone();
        if t0 == "(" {
            self.idx += 1;
            v = self.expr(0);
            self.idx += 1;
        } else if t0 == "-" {
            self.idx += 1;
            let inner = self.expr(3);
            v = Solution::neg(&inner);
        } else if t0.as_bytes()[0].is_ascii_digit() {
            let val: i32 = t0.parse().unwrap();
            if val != 0 {
                v = vec![(vec![], val)];
            }
        } else if let Some(&val) = self.d.get(&t0) {
            if val != 0 {
                v = vec![(vec![], val)];
            }
        } else {
            v = vec![(vec![t0.clone()], 1)];
        }
        while self.idx < self.ts.len().saturating_sub(2)
            && Solution::prec(&self.ts[self.idx + 1]) > p
        {
            let op = self.ts[self.idx + 1].clone();
            self.idx += 2;
            let v2 = self.expr(Solution::prec(&op));
            v = match op.as_str() {
                "+" => Solution::add(&v, &v2),
                "-" => Solution::sub(&v, &v2),
                "*" => Solution::mult(&v, &v2),
                _ => v,
            };
        }
        v
    }
}

impl Solution {
    pub fn basic_calculator_iv(
        s: String,
        evalvars: Vec<String>,
        evalints: Vec<i32>,
    ) -> Vec<String> {
        let s: String = s.chars().filter(|&c| c != ' ').collect();
        let mut c = Calc770 { d: HashMap::new(), ts: Vec::new(), idx: 0 };
        for (i, name) in evalvars.iter().enumerate() {
            c.d.insert(name.clone(), evalints[i]);
        }
        // 模拟 re.findall(r'\d+|[-()+*]|[^-()+*]+')
        let bytes = s.as_bytes();
        let mut i = 0usize;
        while i < bytes.len() {
            let ch = bytes[i];
            if ch.is_ascii_digit() {
                let a = i;
                while i < bytes.len() && bytes[i].is_ascii_digit() {
                    i += 1;
                }
                c.ts.push(s[a..i].to_string());
            } else if ch == b'-' || ch == b'(' || ch == b')' || ch == b'+' || ch == b'*' {
                c.ts.push((ch as char).to_string());
                i += 1;
            } else {
                let a = i;
                while i < bytes.len()
                    && !bytes[i].is_ascii_digit()
                    && bytes[i] != b'-'
                    && bytes[i] != b'('
                    && bytes[i] != b')'
                    && bytes[i] != b'+'
                    && bytes[i] != b'*'
                {
                    i += 1;
                }
                c.ts.push(s[a..i].to_string());
            }
        }
        let res = c.expr(3);
        let mut full = String::new();
        for (v, coef) in &res {
            let rev: Vec<&String> = v.iter().rev().collect();
            let name: Vec<String> = rev.iter().map(|s| s.to_string()).collect();
            full.push_str(&format!("{} * {}", coef, name.join("*")));
        }
        let trimmed = full.trim_matches(|ch| ch == '+' || ch == ' ').to_string();
        vec![trimmed]
    }
}
