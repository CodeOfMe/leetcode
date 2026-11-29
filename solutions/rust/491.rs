// 491. Non-decreasing Subsequences
use std::collections::HashSet;

impl Solution {
    pub fn find_subsequences(nums: Vec<i32>) -> Vec<Vec<i32>> {
        // 用 HashSet 去重，忠实还原 Python 集合的增量构造：
        // 每来一个 num，把集合中“空或末尾<=num”的序列追加 num 后并回集合。
        let mut subs: HashSet<Vec<i32>> = HashSet::new();
        subs.insert(Vec::new());
        for &num in nums.iter() {
            let mut add: Vec<Vec<i32>> = Vec::new();
            for sub in subs.iter() {
                if sub.is_empty() || sub[sub.len() - 1] <= num {
                    let mut t = sub.clone();
                    t.push(num);
                    add.push(t);
                }
            }
            for t in add {
                subs.insert(t);
            }
        }
        let mut res: Vec<Vec<i32>> = Vec::new();
        for sub in subs.iter() {
            if sub.len() >= 2 {
                res.push(sub.clone());
            }
        }
        res
    }
}
