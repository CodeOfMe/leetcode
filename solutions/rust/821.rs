// 821. Shortest Distance to a Character
impl Solution {
    // 两次扫描：正向记录到左侧最近 C 的距离，反向记录到右侧最近 C 的距离，取较小者。
    pub fn shortest_to_char(s: String, c: char) -> Vec<i32> {
        let chars: Vec<char> = s.chars().collect();
        let n = chars.len();
        let mut res = vec![0i32; n];
        let mut prev: i32 = -(n as i32) - 1;
        for i in 0..n {
            if chars[i] == c {
                prev = i as i32;
            }
            res[i] = (i as i32) - prev;
        }
        prev = 2 * (n as i32) + 1;
        for i in (0..n).rev() {
            if chars[i] == c {
                prev = i as i32;
            }
            let d = prev - (i as i32);
            if d < res[i] {
                res[i] = d;
            }
        }
        res
    }
}
