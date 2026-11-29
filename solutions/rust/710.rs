// 710. Random Pick with Blacklist (忠实还原 Python 顺序挑选逻辑)
use std::collections::HashSet;

struct Solution {
    forbidden: HashSet<i32>, // 黑名单集合
    used: HashSet<i32>,      // 已用集合
    n: i32,
    cur: i32,
}

impl Solution {
    fn new(n: i32, blacklist: Vec<i32>) -> Self {
        let forbidden: HashSet<i32> = blacklist.into_iter().collect();
        Solution { forbidden, used: HashSet::new(), n, cur: 0 }
    }

    fn pick(&mut self) -> i32 {
        while self.forbidden.contains(&self.cur) {
            self.cur += 1; // 跳过禁止数字
        }
        let num;
        if self.cur < self.n {
            num = self.cur;
            self.cur += 1;
        } else {
            // 取已用集合之一
            num = *self.used.iter().next().unwrap();
            self.used.remove(&num);
        }
        self.used.insert(num); // 加入已用集合
        num
    }
}
