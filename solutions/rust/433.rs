// 433. 最小基因变化
// 广度优先逐层扩展：每层尝试替换单个字符，命中基因库后移除避免重复访问
use std::collections::HashSet;

impl Solution {
    pub fn min_mutation(start: String, end: String, bank: Vec<String>) -> i32 {
        let mut genes: HashSet<String> = bank.into_iter().collect();
        let mut bfs: Vec<String> = vec![start];
        let mut cnt: i32 = 0;
        while !bfs.is_empty() {
            let mut arr: Vec<String> = Vec::new();
            for g in bfs {
                if g == end {
                    return cnt;
                }
                let bytes = g.as_bytes();
                for i in 0..bytes.len() {
                    for &c in [b'A', b'G', b'T', b'C'].iter() {
                        if c == bytes[i] {
                            continue;
                        }
                        let mut nb = bytes.to_vec();
                        nb[i] = c;
                        let s = String::from_utf8(nb).unwrap();
                        if genes.contains(&s) {
                            arr.push(s.clone());
                            genes.remove(&s);
                        }
                    }
                }
            }
            bfs = arr;
            cnt += 1;
        }
        -1
    }
}
