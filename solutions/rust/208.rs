// 208. Implement Trie (Prefix Tree)
#[derive(Default)]
struct TrieNode {
    children: [Option<Box<TrieNode>>; 26],
    last: bool,
}

pub struct Trie {
    root: Box<TrieNode>,
}

impl Trie {
    pub fn new() -> Self {
        Trie { root: Box::new(TrieNode::default()) }
    }

    pub fn insert(&mut self, word: String) {
        let mut cur: &mut TrieNode = &mut self.root;
        for c in word.chars() {
            let idx = (c as u8 - b'a') as usize;
            if cur.children[idx].is_none() {
                cur.children[idx] = Some(Box::new(TrieNode::default()));
            }
            cur = cur.children[idx].as_mut().unwrap();
        }
        cur.last = true;
    }

    pub fn search(&self, word: String) -> bool {
        // 查找单词：沿 word 下行并检查结尾标记。
        match self.walk(&word) {
            Some(node) => node.last,
            None => false,
        }
    }

    pub fn starts_with(&self, prefix: String) -> bool {
        // 查找前缀：沿前缀下行，能走通即可。
        self.walk(&prefix).is_some()
    }

    fn walk(&self, word: &str) -> Option<&TrieNode> {
        let mut cur: &TrieNode = &self.root;
        for c in word.chars() {
            let idx = (c as u8 - b'a') as usize;
            match &cur.children[idx] {
                Some(child) => cur = child,
                None => return None,
            }
        }
        Some(cur)
    }
}
