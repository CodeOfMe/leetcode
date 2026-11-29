// 781. Rabbits in Forest
use std::collections::HashMap;

impl Solution {
    // 统计每种回答 ans 当前已计数的人数 dic[ans]。
    // 若 ans 没出现过，或当前组已计数人数 > ans（装不下 ans+1 人），
    // 则新开一组，结果加上 ans+1；否则当前组计数加一。
    pub fn num_rabbits(answers: Vec<i32>) -> i32 {
        let mut dic: HashMap<i32, i32> = HashMap::new();
        let mut res = 0;
        for &ans in &answers {
            match dic.get(&ans) {
                Some(&cnt) if cnt <= ans => {
                    dic.insert(ans, cnt + 1);
                }
                _ => {
                    dic.insert(ans, 1);
                    res += ans + 1;
                }
            }
        }
        res
    }
}
