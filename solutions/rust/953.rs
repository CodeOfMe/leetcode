// 953. Verifying an Alien Dictionary
impl Solution {
    pub fn is_alien_sorted(words: Vec<String>, order: String) -> bool {
        let mut ind = [0i32; 256];             // 字符 -> 外星字母表次序
        for (i, c) in order.bytes().enumerate() {
            ind[c as usize] = i as i32;
        }
        for w in 0..words.len().saturating_sub(1) {
            let a = words[w].as_bytes();
            let b = words[w + 1].as_bytes();
            // 较短单词是较长单词前缀时，顺序错误
            if a.len() > b.len() && &a[..b.len()] == b {
                return false;
            }
            let kmax = a.len().min(b.len());
            for k in 0..kmax {
                let x = ind[a[k] as usize];
                let y = ind[b[k] as usize];
                if x < y { break; }            // 找到正确顺序
                else if x > y { return false; }
            }
        }
        true
    }
}
