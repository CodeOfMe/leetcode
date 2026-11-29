// 1209. Remove All Adjacent Duplicates in String II
impl Solution {
    // 栈记录 (字符, 连续次数)；达到 k 次则弹出
    pub fn remove_duplicates(s: String, k: i32) -> String {
        let mut stack: Vec<(char, i32)> = Vec::new();
        for c in s.chars() {
            if stack.last().map_or(true, |&(ch, _)| ch != c) {
                stack.push((c, 1));
            } else {
                stack.last_mut().unwrap().1 += 1;
            }
            if stack.last().map_or(false, |&(_, cnt)| cnt == k) {
                stack.pop(); // 达到 k 次，弹出
            }
        }
        let mut res = String::new();
        for (c, cnt) in &stack {
            for _ in 0..*cnt {
                res.push(*c);
            }
        }
        res
    }
}
