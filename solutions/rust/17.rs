// 17. Letter Combinations of a Phone Number
impl Solution {
    // 逐位做笛卡尔积：res 初始为 [""]，每读一个数字把当前结果与各字母拼接
    pub fn letter_combinations(digits: String) -> Vec<String> {
        let dic: Vec<(char, &str)> = vec![
            ('2', "abc"), ('3', "def"), ('4', "ghi"), ('5', "jkl"),
            ('6', "mno"), ('7', "pqrs"), ('8', "tuv"), ('9', "wxyz"),
        ];
        let letters_of = |dig: char| -> &str {
            for &(d, s) in &dic {
                if d == dig { return s; }
            }
            ""
        };
        let mut res: Vec<String> = vec![String::new()];
        for dig in digits.chars() {
            let mut tmp: Vec<String> = Vec::new();
            let letters = letters_of(dig);
            for y in &res {
                for x in letters.chars() {
                    let mut s = y.clone();
                    s.push(x);
                    tmp.push(s);
                }
            }
            res = tmp;
        }
        if digits.is_empty() {
            return vec![]; // 空输入返回空（等价 any(res)）
        }
        res
    }
}
