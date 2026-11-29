// 952. Largest Component Size by Common Factor
use std::collections::HashMap;

impl Solution {
    fn find(parent: &mut Vec<usize>, i: usize) -> usize {
        if parent[i] != i {
            let p = parent[i];
            let r = Self::find(parent, p);
            parent[i] = r;
        }
        parent[i]
    }

    fn prime_factors(mut n: i32) -> Vec<i32> {
        let mut res = Vec::new();
        if n % 2 == 0 {
            res.push(2);
            while n % 2 == 0 { n /= 2; }
        }
        let mut i = 3;
        while (i as i64) * (i as i64) <= n as i64 {
            if n % i == 0 {
                res.push(i);
                while n % i == 0 { n /= i; }
            }
            i += 2;
        }
        if n > 2 { res.push(n); }
        res
    }

    pub fn largest_component_size(a: Vec<i32>) -> i32 {
        let n = a.len();
        let mut parent: Vec<usize> = (0..n).collect();
        let mut dic: HashMap<i32, usize> = HashMap::new(); // 质因数 -> 最近出现的索引
        for i in 0..n {
            for p in Self::prime_factors(a[i]) {
                if let Some(&j) = dic.get(&p) {
                    let ri = Self::find(&mut parent, i);
                    let rj = Self::find(&mut parent, j);
                    parent[ri] = rj;
                }
                dic.insert(p, i);
            }
        }
        let mut cnt: HashMap<usize, i32> = HashMap::new();
        let mut best = 0;
        for i in 0..n {
            let r = Self::find(&mut parent, i);
            let c = cnt.entry(r).or_insert(0);
            *c += 1;
            if *c > best { best = *c; }
        }
        best
    }
}
