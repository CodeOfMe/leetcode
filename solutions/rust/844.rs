// 844. Backspace String Compare
impl Solution {
    // 辅助函数：构建新字符串，忽略删除标记 '#'
    fn construct(s: &str) -> String {
        let mut new_s: Vec<char> = Vec::new();
        for c in s.chars() {
            if c == '#' {
                new_s.pop(); // 退格
            } else {
                new_s.push(c); // 普通字符入栈
            }
        }
        new_s.into_iter().collect()
    }

    // 比较两个字符串在执行删除操作后是否相等
    pub fn backspace_compare(s: String, t: String) -> bool {
        Self::construct(&s) == Self::construct(&t)
    }
}
