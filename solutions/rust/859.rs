// 859. Buddy Strings
use std::collections::HashSet;

impl Solution {
    // 判断能否交换 s 中的两个字符使 s 与 goal 相同
    pub fn buddy_strings(s: String, goal: String) -> bool {
        let a: Vec<char> = s.chars().collect();
        let b: Vec<char> = goal.chars().collect();
        if a.len() != b.len() {
            return false; // 长度不等
        }
        let mut diff: Vec<(char, char)> = Vec::new();
        let mut seen: HashSet<char> = HashSet::new();
        let mut has_duplicate = false; // s 中是否有重复字符
        for i in 0..a.len() {
            if !seen.insert(a[i]) {
                has_duplicate = true;
            }
            if a[i] != b[i] {
                diff.push((a[i], b[i]));
            }
        }
        // 恰两处不同且可互换，或完全相同且有重复字符
        if diff.len() == 2 {
            return diff[0].0 == diff[1].1 && diff[0].1 == diff[1].0;
        }
        if diff.is_empty() {
            return has_duplicate;
        }
        false
    }
}
