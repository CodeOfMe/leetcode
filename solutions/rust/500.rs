// 500. Keyboard Row
impl Solution {
    pub fn find_words(words: Vec<String>) -> Vec<String> {
        // 三行字符集合，判定单词小写后是否全落同一行。
        let rows: Vec<&str> = vec!["qwertyuiop", "asdfghjkl", "zxcvbnm"];
        let mut res: Vec<String> = Vec::new();
        for w in words {
            let low = w.to_lowercase();
            for row in &rows {
                let ok = low.chars().all(|c| row.contains(c));
                if ok {
                    res.push(w);
                    break;
                }
            }
        }
        res
    }
}
