// 126. Word Ladder II
use std::collections::{HashMap, HashSet};

impl Solution {
    // 逐层 BFS 扩展路径：layer 记录每个单词对应的所有到达路径，
    // 整层访问完后把该层单词从词表移除，保证只产生最短路径。
    pub fn find_ladders(begin_word: String, end_word: String, word_list: Vec<String>) -> Vec<Vec<String>> {
        let mut words: HashSet<String> = word_list.into_iter().collect();
        let mut res: Vec<Vec<String>> = Vec::new();
        if !words.contains(&end_word) {
            return res;
        }

        let mut layer: HashMap<String, Vec<Vec<String>>> = HashMap::new();
        layer.insert(begin_word.clone(), vec![vec![begin_word.clone()]]);

        while !layer.is_empty() {
            let mut newlayer: HashMap<String, Vec<Vec<String>>> = HashMap::new();
            for (w, paths) in layer.into_iter() {
                if w == end_word {
                    for p in paths {
                        res.push(p);
                    }
                    continue;
                }
                let mut arr: Vec<char> = w.chars().collect();
                let n = arr.len();
                for i in 0..n {
                    let old = arr[i];
                    for c in 'a'..='z' {
                        if c == old {
                            continue;
                        }
                        arr[i] = c;
                        let nw: String = arr.iter().collect();
                        if words.contains(&nw) {
                            for p in paths.iter() {
                                let mut np = p.clone();
                                np.push(nw.clone());
                                newlayer.entry(nw.clone()).or_insert_with(Vec::new).push(np);
                            }
                        }
                    }
                    arr[i] = old;
                }
            }
            // 移除已访问的单词
            for w in newlayer.keys() {
                words.remove(w);
            }
            layer = newlayer;
        }
        res
    }
}
