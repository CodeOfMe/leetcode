// 127. Word Ladder
use std::collections::HashSet;

impl Solution {
    // 逐层 BFS 求最短转换序列长度：每层尝试所有单字母替换，
    // 命中 endWord 时返回路径长度；整层访问后从词表移除已见单词。
    pub fn ladder_length(begin_word: String, end_word: String, word_list: Vec<String>) -> i32 {
        let mut words: HashSet<String> = word_list.into_iter().collect();
        if !words.contains(&end_word) {
            return 0;
        }

        let mut layer: HashSet<String> = HashSet::new();
        layer.insert(begin_word);
        let mut len = 1;

        while !layer.is_empty() {
            len += 1;
            let mut newlayer: HashSet<String> = HashSet::new();
            for w in &layer {
                let mut b: Vec<u8> = w.as_bytes().to_vec();
                for i in 0..b.len() {
                    let old = b[i];
                    for c in b'a'..=b'z' {
                        if c == old {
                            continue;
                        }
                        b[i] = c;
                        let nw: String = String::from_utf8(b.clone()).unwrap();
                        if nw == end_word {
                            return len;
                        }
                        if words.contains(&nw) {
                            newlayer.insert(nw);
                        }
                    }
                    b[i] = old;
                }
            }
            // 移除已访问的单词
            for w in &newlayer {
                words.remove(w);
            }
            layer = newlayer;
        }
        0
    }
}
