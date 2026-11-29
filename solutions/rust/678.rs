// 678. Valid Parenthesis String
impl Solution {
    // 两个向量分别记录左括号与星号下标，最后用星号匹配剩余左括号
    pub fn check_valid_string(s: String) -> bool {
        let mut left: Vec<usize> = Vec::new();
        let mut star: Vec<usize> = Vec::new();
        for (i, c) in s.chars().enumerate() {
            match c {
                '(' => left.push(i),
                '*' => star.push(i),
                _ => {
                    if let Some(_) = left.pop() {
                    } else if let Some(_) = star.pop() {
                    } else {
                        return false;
                    }
                }
            }
        }
        // 星号需在左括号之后才能填补
        while let (Some(&l), Some(&st)) = (left.last(), star.last()) {
            if l < st {
                left.pop();
                star.pop();
            } else {
                break;
            }
        }
        left.is_empty()
    }
}
