// 904. Fruit Into Baskets
use std::collections::HashMap;

impl Solution {
    // 滑动窗口：last 记录每种水果最后出现的位置。
    // 当已记录 2 种水果且当前水果是新种类时，丢弃最后出现最早的那种，
    // 左指针 i 移到该位置之后。res 取窗口最大长度。
    pub fn total_fruit(tree: Vec<i32>) -> i32 {
        let mut res = 0i32;
        let mut i = 0i32;
        let mut last: HashMap<i32, i32> = HashMap::new();

        for (j, &val) in tree.iter().enumerate() {
            let j = j as i32;
            // 当前已记录 2 种且当前水果未出现过：丢弃最后出现最早的那种
            if last.len() == 2 && !last.contains_key(&val) {
                let pre = *last.values().min().unwrap();
                i = pre + 1;
                last.remove(&tree[pre as usize]);
            }
            last.insert(val, j);
            res = res.max(j - i + 1);
        }
        res
    }
}
