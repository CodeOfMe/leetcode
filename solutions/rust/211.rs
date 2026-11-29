// 211. Design Add and Search Words Data Structure
// 字典树，search 用"前沿节点引用集合"逐字符扩展，支持通配符 '.'。
#[derive(Default)]
struct TrieNode211 {
    children: [Option<Box<TrieNode211>>; 26],
    last: bool,
}

pub struct WordDictionary {
    root: Box<TrieNode211>,
}

impl WordDictionary {
    pub fn new() -> Self {
        WordDictionary { root: Box::new(TrieNode211::default()) }
    }

    pub fn add_word(&mut self, word: String) {
        let mut cur: &mut TrieNode211 = &mut self.root;
        for c in word.chars() {
            let idx = (c as u8 - b'a') as usize;
            if cur.children[idx].is_none() {
                cur.children[idx] = Some(Box::new(TrieNode211::default()));
            }
            cur = cur.children[idx].as_mut().unwrap();
        }
        cur.last = true;
    }

    pub fn search(&self, word: String) -> bool {
        // words 保存当前层候选节点引用，逐字符扩展。
        let mut words: Vec<&TrieNode211> = vec![&self.root];
        for c in word.chars() {
            let mut next: Vec<&TrieNode211> = Vec::new();
            if c == '.' {
                for node in &words {
                    for child in node.children.iter() {
                        if let Some(ch) = child {
                            next.push(ch);
                        }
                    }
                }
            } else {
                let idx = (c as u8 - b'a') as usize;
                for node in &words {
                    if let Some(ch) = &node.children[idx] {
                        next.push(ch);
                    }
                }
            }
            words = next;
        }
        words.iter().any(|n| n.last)
    }
}
