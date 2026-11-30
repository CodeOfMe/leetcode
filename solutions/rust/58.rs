// 58. Length of Last Word
impl Solution {
    pub fn length_of_last_word(s: String) -> i32 {
        if s.is_empty() {
            return 0;
        }
        let mut count = 0i32;
        let mut prev_count = 0i32;
        for letter in s.chars() {
            if count > 0 {
                prev_count = count; // 记录前一个单词长度
            }
            if letter == ' ' {
                count = 0;
                continue;
            }
            count += 1;
        }
        if count > 0 {
            count
        } else {
            prev_count
        }
    }
}
