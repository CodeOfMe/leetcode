// 925. Long Pressed Name
impl Solution {
    // 判断 typed 是否为 name 的长按变形
    pub fn is_long_pressed_name(name: String, typed: String) -> bool {
        let name: Vec<char> = name.chars().collect();
        let mut pre: Option<char> = None; // 前一个字符
        let mut i = 0usize;               // name 索引
        for c in typed.chars() {
            if i < name.len() && c == name[i] {
                pre = Some(name[i]);
                i += 1; // 与 name 当前字符匹配，前进
            } else if Some(c) != pre {
                return false; // 与长按的前一字符也不同
            }
        }
        i == name.len() // name 是否已全部匹配
    }
}
