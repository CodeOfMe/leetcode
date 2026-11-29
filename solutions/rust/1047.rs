// 1047. Remove All Adjacent Duplicates In String
impl Solution {
    // 用栈去除相邻重复字符
    pub fn remove_duplicates(s: String) -> String {
        let mut stack: Vec<char> = Vec::new();
        for c in s.chars() {
            if stack.last() == Some(&c) {
                stack.pop();
            } else {
                stack.push(c);
            }
        }
        stack.into_iter().collect()
    }
}
