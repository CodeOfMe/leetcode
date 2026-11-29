// 839. Similar String Groups
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn num_similar_groups(a: Vec<String>) -> i32 {
        // 去重，得到唯一节点集合
        let strs: HashSet<String> = a.iter().cloned().collect();
        let uniq: Vec<String> = strs.iter().cloned().collect();
        let l = a[0].len();
        let mut edges: HashMap<String, Vec<String>> = HashMap::new();
        for s in &uniq {
            edges.insert(s.clone(), Vec::new());
        }
        if a.len() >= 2 * l {
            // 分支一：枚举交换两个字符的变体
            for s in &uniq {
                let mut ch: Vec<u8> = s.as_bytes().to_vec();
                for i in 0..l - 1 {
                    for j in i + 1..l {
                        ch.swap(i, j);
                        let ts = String::from_utf8(ch.clone()).unwrap();
                        if strs.contains(&ts) {
                            edges.get_mut(s).unwrap().push(ts.clone());
                            edges.get_mut(&ts).unwrap().push(s.clone());
                        }
                        ch.swap(i, j);
                    }
                }
            }
        } else {
            // 分支二：两两比较，相同字符数 == len-2 视为相似
            let n = uniq.len();
            for p in 0..n {
                for q in p + 1..n {
                    let same = uniq[p]
                        .bytes()
                        .zip(uniq[q].bytes())
                        .filter(|(x, y)| x == y)
                        .count();
                    if same == l - 2 {
                        edges.get_mut(&uniq[p]).unwrap().push(uniq[q].clone());
                        edges.get_mut(&uniq[q]).unwrap().push(uniq[p].clone());
                    }
                }
            }
        }
        let mut visited: HashSet<String> = HashSet::new();
        let mut res = 0;
        for s in &uniq {
            if visited.contains(s) {
                continue;
            }
            res += 1;
            let mut stack: Vec<String> = vec![s.clone()];
            visited.insert(s.clone());
            while let Some(cur) = stack.pop() {
                for v in edges.get(&cur).unwrap() {
                    if !visited.contains(v) {
                        visited.insert(v.clone());
                        stack.push(v.clone());
                    }
                }
            }
        }
        res
    }
}
