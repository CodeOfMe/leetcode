// 917. Reverse Only Letters
impl Solution {
    pub fn reverse_only_letters(s: String) -> String {
        // 先筛出所有字母，再遍历原串，字母位置倒序回填
        let mut chars: Vec<char> = s.chars().collect();
        let letters: Vec<char> = chars.iter().cloned().filter(|c| c.is_alphabetic()).collect();
        let mut p = letters.len();
        for c in chars.iter_mut() {
            if c.is_alphabetic() {
                p -= 1;
                *c = letters[p];
            }
        }
        chars.into_iter().collect()
    }
}
