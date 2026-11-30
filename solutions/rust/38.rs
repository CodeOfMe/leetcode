// 38. Count and Say
impl Solution {
    pub fn count_and_say(n: i32) -> String {
        // 初始字符串为 "1"，循环 n-1 次生成第 n 个序列
        let mut curr = String::from("1");
        for _ in 0..n - 1 {
            let mut tmp = String::new();
            let mut cnt = 1;
            let chars: Vec<char> = curr.chars().collect();
            let len = chars.len();
            // 遍历当前字符串的每一个字符，做游程编码
            for j in 0..len {
                if j > 0 && chars[j - 1] == chars[j] {
                    cnt += 1;
                } else if j > 0 {
                    tmp.push_str(&cnt.to_string());
                    tmp.push(chars[j - 1]);
                    cnt = 1;
                }
                if j == len - 1 {
                    tmp.push_str(&cnt.to_string());
                    tmp.push(chars[j]);
                }
            }
            curr = tmp;
        }
        curr
    }
}
