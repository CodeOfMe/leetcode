// 30. Substring with Concatenation of All Words
use std::collections::HashMap;

impl Solution {
    pub fn find_substring(s: String, words: Vec<String>) -> Vec<i32> {
        // 找出包含所有单词（任意顺序拼接）的子串起始位置
        if s.is_empty() || words.is_empty() {
            return vec![];
        }

        // 统计每个单词出现次数
        let mut cnt: HashMap<&str, i32> = HashMap::new();
        for w in &words {
            *cnt.entry(w.as_str()).or_insert(0) += 1;
        }

        let l_word = words[0].len();
        let cnt_words = words.len();
        let l_words = l_word * cnt_words;
        let sb = s.as_bytes();
        let ls = sb.len();

        let mut res: Vec<i32> = vec![];

        // 仅按单词长度对齐的起点才有意义；逐一起点尝试匹配
        for i in 0..=ls.saturating_sub(l_words) {
            let mut cur = cnt.clone();
            let mut j = i;
            let mut ok = true;

            for _ in 0..cnt_words {
                if j + l_word > ls {
                    ok = false;
                    break;
                }
                // 仅当切片落在合法 UTF-8 边界时才按 str 取值，否则该起点不匹配
                let w = match std::str::from_utf8(&sb[j..j + l_word]) {
                    Ok(w) => w,
                    Err(_) => {
                        ok = false;
                        break;
                    }
                };

                if let Some(c) = cur.get_mut(w) {
                    if *c == 1 {
                        cur.remove(w);
                    } else {
                        *c -= 1;
                    }
                } else {
                    ok = false;
                    break;
                }

                j += l_word;
            }

            if ok && cur.is_empty() {
                res.push(i as i32);
            }
        }

        res
    }
}
