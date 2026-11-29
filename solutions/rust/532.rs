// 532. K-diff Pairs in an Array
use std::collections::HashMap;

impl Solution {
    // 忠实移植 Python 的字典计数逻辑。用 HashMap 记录每个数字出现次数。
    pub fn find_pairs(nums: Vec<i32>, k: i32) -> i32 {
        let mut dic: HashMap<i32, i32> = HashMap::new();
        let mut pair = 0;
        for &num in &nums {
            let mk = num as i64 - k as i64;
            let pk = num as i64 + k as i64;
            let in_minus = mk >= i32::MIN as i64 && mk <= i32::MAX as i64
                && dic.contains_key(&(mk as i32));
            let in_plus = pk >= i32::MIN as i64 && pk <= i32::MAX as i64
                && dic.contains_key(&(pk as i32));
            let has_num = dic.contains_key(&num);
            let cond = (in_minus || in_plus)
                && (!has_num || (k == 0 && dic[&num] == 1))
                && k >= 0;
            if cond {
                if in_minus && k != 0 { pair += 1; }
                if in_plus { pair += 1; }
                if has_num {
                    let c = dic.get_mut(&num).unwrap();
                    *c += 1;
                    continue;
                }
            }
            if !has_num {
                dic.insert(num, 1);
            }
        }
        pair
    }
}
