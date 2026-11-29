// 777. Swap Adjacent in LR String
use std::collections::HashMap;

impl Solution {
    pub fn can_transform(start: String, end: String) -> bool {
        // 判断能否通过平移 'L' 和 'R' 把 start 变成 end。
        // 用字典记录 'L' 和 'R' 在 start 和 end 中的位置，然后比较验证。
        let mut s: HashMap<char, Vec<usize>> = HashMap::new();
        let mut e: HashMap<char, Vec<usize>> = HashMap::new();

        // 不含 'X' 的字符序列
        let mut new_s = String::new();
        let mut new_e = String::new();

        // 记录 start 中 'L'、'R' 的位置
        for (i, c) in start.chars().enumerate() {
            if c != 'X' {
                new_s.push(c);
                s.entry(c).or_default().push(i);
            }
        }
        // 记录 end 中 'L'、'R' 的位置
        for (i, c) in end.chars().enumerate() {
            if c != 'X' {
                new_e.push(c);
                e.entry(c).or_default().push(i);
            }
        }

        let empty: Vec<usize> = Vec::new();
        let s_l = s.get(&'L').unwrap_or(&empty);
        let s_r = s.get(&'R').unwrap_or(&empty);
        let e_l = e.get(&'L').unwrap_or(&empty);
        let e_r = e.get(&'R').unwrap_or(&empty);

        // 字符序列需一致，且 'L'、'R' 数量相同
        if new_s == new_e && s_l.len() == e_l.len() && s_r.len() == e_r.len() {
            // 'R' 只能向右移动，'L' 只能向左移动，验证位置合法性
            if s_r.iter().zip(e_r.iter()).all(|(a, b)| a <= b)
                && s_l.iter().zip(e_l.iter()).all(|(a, b)| a >= b)
            {
                return true;
            }
        }
        false
    }
}
