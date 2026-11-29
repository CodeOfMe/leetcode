// 1249. Minimum Remove to Make Valid Parentheses
impl Solution {
    // 两遍扫描：第一遍正序丢多余右括号，第二遍对反转串丢多余左括号；每遍后反转结果
    pub fn min_remove_to_make_valid(s: String) -> String {
        let mut s: Vec<char> = s.chars().collect();
        let (mut l, mut r) = ('(', ')');
        for _ in 0..2 {
            let mut res: Vec<char> = Vec::new();
            let mut b = 0i32;
            for &c in &s {
                if c == r && b <= 0 {
                    continue;
                }
                if c == l {
                    b += 1;
                }
                if c == r {
                    b -= 1;
                }
                res.push(c);
            }
            res.reverse();
            s = res;
            std::mem::swap(&mut l, &mut r);
        }
        s.into_iter().collect()
    }
}
