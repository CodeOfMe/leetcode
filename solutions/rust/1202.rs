// 1202. Smallest String With Swaps
use std::collections::HashMap;

impl Solution {
    fn find(p: &mut Vec<usize>, x: usize) -> usize {
        if x != p[x] {
            let r = Self::find(p, p[x]); // 路径压缩
            p[x] = r;
        }
        p[x]
    }

    // 并查集按连通分量收集字符，排序后按位置取最小字符
    pub fn smallest_string_with_swaps(s: String, pairs: Vec<Vec<i32>>) -> String {
        let n = s.len();
        let mut p: Vec<usize> = (0..n).collect();
        for pr in &pairs {
            let (x, y) = (pr[0] as usize, pr[1] as usize);
            let (rx, ry) = (Self::find(&mut p, x), Self::find(&mut p, y));
            p[rx] = ry;
        }

        let mut m: HashMap<usize, Vec<char>> = HashMap::new(); // 连通分量 -> 字符
        for i in 0..n {
            let r = Self::find(&mut p, i);
            m.entry(r).or_default().push(s.as_bytes()[i] as char);
        }
        for v in m.values_mut() {
            v.sort(); // 升序
        }

        let mut idx: HashMap<usize, usize> = HashMap::new();
        let mut res = String::new();
        for i in 0..n {
            let r = Self::find(&mut p, i);
            let j = idx.entry(r).or_insert(0);
            res.push(m[&r][*j]);
            *j += 1;
        }
        res
    }
}
