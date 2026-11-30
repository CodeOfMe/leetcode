// 132. Palindrome Partitioning II
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashSet};

impl Solution {
    pub fn min_cut(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        if n == 0 {
            return 0;
        }
        let base = n + 1;

        // pal[i] 记录从 i 出发所有回文子串的结束位置 j+1
        let mut pal: Vec<Vec<usize>> = vec![Vec::new(); n];
        for i in 0..n {
            for j in i..n {
                let mut ok = true;
                let (mut a, mut c) = (i, j);
                while a < c {
                    if b[a] != b[c] {
                        ok = false;
                        break;
                    }
                    a += 1;
                    if c == 0 { break; }
                    c -= 1;
                }
                if ok {
                    pal[i].push(j + 1);
                }
            }
        }

        // 小根堆（Reverse），状态打包为 cuts*base + (n-pos)，等价于按 (cuts, -pos) 升序
        let mut heap: BinaryHeap<Reverse<i64>> = BinaryHeap::new();
        let mut used: HashSet<i64> = HashSet::new();
        let start = 0 * base as i64 + (n - 0) as i64;
        heap.push(Reverse(start));
        used.insert(start);

        while let Some(Reverse(key)) = heap.pop() {
            let cuts = (key / base as i64) as i64;
            let pos = n as i64 - (key % base as i64);

            // 到达末尾：返回切割次数减一（最后一刀不需要）
            if pos == n as i64 {
                return (cuts - 1) as i32;
            }

            for &j in &pal[pos as usize] {
                let nk = (cuts + 1) * base as i64 + (n as i64 - j as i64);
                if !used.contains(&nk) {
                    used.insert(nk);
                    heap.push(Reverse(nk));
                }
            }
        }
        0
    }
}
