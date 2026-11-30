// 140. 单词拆分 II
// 与原实现一致：先用 breakable 预判能否拆分，再用队列做广度优先搜索枚举所有方案。
use std::collections::HashSet;

impl Solution {
    pub fn word_break(s: String, word_dict: Vec<String>) -> Vec<String> {
        let s = s.as_str();
        let words: HashSet<&str> = word_dict.iter().map(|x| x.as_str()).collect();

        // breakable：判断 s 是否能被字典中的单词整体分割
        let breakable = {
            let mut rightmosts: Vec<usize> = vec![0];
            let mut ok = false;
            'outer: for i in 1..=s.len() {
                for k in 0..rightmosts.len() {
                    let last = rightmosts[k];
                    if words.contains(&s[last..i]) {
                        rightmosts.push(i);
                        if i == s.len() {
                            ok = true;
                            break 'outer;
                        }
                        break;
                    }
                }
            }
            ok
        };

        let mut res: Vec<String> = Vec::new();
        if breakable {
            // 队列里的状态是 (已拼好的句子, 当前起点下标)
            let mut q: Vec<(String, usize)> = vec![("".to_string(), 0)];
            for j in 1..=s.len() {
                // new 初始为 q 的拷贝
                let mut newq = q.clone();
                for (seq, i) in q.iter() {
                    if words.contains(&s[*i..j]) {
                        // 对应 Python 的 seq and seq + " " + word or word
                        let joined = if seq.is_empty() {
                            s[*i..j].to_string()
                        } else {
                            format!("{} {}", seq, &s[*i..j])
                        };
                        if j == s.len() {
                            res.push(joined);
                        } else {
                            newq.push((joined, j));
                        }
                    }
                }
                q = newq;
            }
        }
        res
    }
}
