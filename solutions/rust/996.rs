// 996. Number of Squareful Arrays
use std::collections::HashMap;

impl Solution {
    fn is_square(s: i32) -> bool {
        let r = (s as f64).sqrt().round() as i32;
        r * r == s
    }

    fn dfs(
        num: i32,
        cnt: &mut HashMap<i32, i32>,
        nex: &HashMap<i32, Vec<i32>>,
        res: &mut i64,
    ) {
        if cnt.is_empty() {
            *res += 1;
        }
        if let Some(nl) = nex.get(&num) {
            for &nw in nl {
                if let Some(c) = cnt.get(&nw).copied() {
                    if c > 0 {
                        if c - 1 == 0 {
                            cnt.remove(&nw);
                        } else {
                            cnt.insert(nw, c - 1);
                        }
                        Self::dfs(nw, cnt, nex, res);
                        *cnt.entry(nw).or_insert(0) += 1;
                    }
                }
            }
        }
    }

    pub fn num_squareful_perms(a: Vec<i32>) -> i32 {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &a {
            *cnt.entry(x).or_insert(0) += 1;
        }
        let mut uniq: Vec<i32> = cnt.keys().copied().collect();
        uniq.sort_unstable();

        // 邻接关系：a+b 为完全平方（按不同值去重）
        let mut nex: HashMap<i32, Vec<i32>> = HashMap::new();
        for &x in &uniq {
            for &y in &uniq {
                if Self::is_square(x + y) {
                    nex.entry(x).or_insert_with(Vec::new).push(y);
                }
            }
        }

        let mut res: i64 = 0;
        for &a0 in &uniq {
            if let Some(c) = cnt.get(&a0).copied() {
                if c - 1 == 0 {
                    cnt.remove(&a0);
                } else {
                    cnt.insert(a0, c - 1);
                }
                Self::dfs(a0, &mut cnt, &nex, &mut res);
                *cnt.entry(a0).or_insert(0) += 1;
            }
        }
        res as i32
    }
}
