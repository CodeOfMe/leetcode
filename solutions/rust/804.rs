// 804. Unique Morse Code Words
use std::collections::HashSet;

impl Solution {
    pub fn unique_morse_representations(words: Vec<String>) -> i32 {
        // 把每个单词转成 Morse 编码，统计不同编码的数量。
        let letters = [
            ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-",
            ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-",
            ".--", "-..-", "-.--", "--..",
        ];
        let mut dic: HashSet<String> = HashSet::new();
        for word in words.iter() {
            let mut code = String::new();
            for ch in word.chars() {
                let idx = (ch as u8 - b'a') as usize;
                code.push_str(letters[idx]);
            }
            dic.insert(code);
        }
        dic.len() as i32
    }
}
