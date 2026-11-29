// 676. Implement Magic Dictionary
use std::collections::HashMap;

// 每个单词每个位置替换成占位符作 key，记录该位置出现过的字符集合(bitmask)
struct MagicDictionary {
    var: HashMap<(usize, Vec<u8>), i32>,
}

impl MagicDictionary {
    fn new() -> Self {
        MagicDictionary { var: HashMap::new() }
    }

    fn build_dict(&mut self, dictionary: Vec<String>) {
        for word in dictionary {
            let mut w = word.into_bytes();
            for i in 0..w.len() {
                let save = w[i];
                w[i] = 0;
                *self.var.entry((i, w.clone())).or_insert(0) |= 1 << (save - b'a');
                w[i] = save;
            }
        }
    }

    fn search(&self, word: String) -> bool {
        let mut w = word.into_bytes();
        for i in 0..w.len() {
            let save = w[i];
            w[i] = 0;
            if let Some(&m) = self.var.get(&(i, w.clone())) {
                if m & !(1 << (save - b'a')) != 0 {
                    return true;
                }
            }
            w[i] = save;
        }
        false
    }
}
