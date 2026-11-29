// 520. Detect Capital
impl Solution {
    // 检查单词的大写使用是否正确：首字母大写且其余全小写，或全大写，或全小写。
    pub fn detect_capital_use(word: String) -> bool {
        let chars: Vec<char> = word.chars().collect();
        let all_upper = chars.iter().all(|c| c.is_uppercase());
        let all_lower = chars.iter().all(|c| c.is_lowercase());
        // 首字母大写且其余全小写
        let first_upper_rest_lower = chars[0].is_uppercase()
            && chars[1..].iter().all(|c| c.is_lowercase());

        first_upper_rest_lower || all_upper || all_lower
    }
}
