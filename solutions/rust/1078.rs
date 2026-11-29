// 1078. Occurrences After Bigram
impl Solution {
    // 查找给定文本中，紧随在特定单词对 (first, second) 之后的第三个单词
    pub fn find_ocurrences(text: String, first: String, second: String) -> Vec<String> {
        // 将输入文本按空格分割成列表形式
        let words: Vec<&str> = text.split(' ').collect();

        // 找到满足 words[i-2]==first 且 words[i-1]==second 的第三词
        let mut res = Vec::new();
        for i in 2..words.len() {
            if words[i - 1] == second && words[i - 2] == first {
                res.push(words[i].to_string());
            }
        }
        res
    }
}
