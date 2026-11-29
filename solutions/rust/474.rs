// 474. Ones And Zeroes
use std::collections::{HashMap, HashSet};

impl Solution {
    // DFS：zeros/ones 剩余配额，cnt 已选数量；用 (zeros,ones,cnt) 记忆键避免重复计算
    fn dfs(st: &mut Vec<i32>, c0: &Vec<i32>, c1: &Vec<i32>, zeros: i32, ones: i32, cnt: i32,
           res: &mut i32, memo: &mut HashSet<(i32, i32, i32)>) {
        let key = (zeros, ones, cnt);
        if !memo.contains(&key) {
            if cnt > *res {
                *res = cnt;
            }
            if zeros != 0 || ones != 0 {
                for i in 0..st.len() {
                    if st[i] != 0 && c0[i] <= zeros && c1[i] <= ones {
                        st[i] -= 1;
                        Self::dfs(st, c0, c1, zeros - c0[i], ones - c1[i], cnt + 1, res, memo);
                        st[i] += 1;
                    }
                }
            }
            memo.insert(key);
        }
    }

    pub fn find_max_form(strs: Vec<String>, m: i32, n: i32) -> i32 {
        // 去重并统计每个串 0/1 个数（Counter(strs)）
        let mut idx: HashMap<String, usize> = HashMap::new();
        let mut st: Vec<i32> = Vec::new();
        let mut c0: Vec<i32> = Vec::new();
        let mut c1: Vec<i32> = Vec::new();
        for s in &strs {
            let id = *idx.entry(s.clone()).or_insert_with(|| {
                let z = s.bytes().filter(|&c| c == b'0').count() as i32;
                let o = s.bytes().filter(|&c| c == b'1').count() as i32;
                let id = st.len();
                st.push(0);
                c0.push(z);
                c1.push(o);
                id
            });
            st[id] += 1;
        }
        let mut res = 0;
        let mut memo = HashSet::new();
        Self::dfs(&mut st, &c0, &c1, m, n, 0, &mut res, &mut memo);
        res
    }
}
