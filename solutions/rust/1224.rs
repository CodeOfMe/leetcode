// 1224. Maximum Equal Frequency
use std::collections::{BTreeMap, HashMap};

impl Solution {
    // 检查是否可以通过去掉最后一个元素使所有数字的出现次数相同，
    // 或者只剩一个出现次数为 1 的独特数字（BTreeMap 的键天然有序）
    fn okay(dic: &BTreeMap<i32, i32>) -> bool {
        if dic.len() == 1 {
            let (k, v) = dic.iter().next().unwrap();
            if *k == 1 || *v == 1 { return true; }
        }
        if dic.len() == 2 {
            let mut it = dic.iter();
            let (c1, v1) = it.next().unwrap();
            let (c2, v2) = it.next().unwrap();
            if (*c2 - *c1 == 1 && *v2 == 1) || (*c1 == 1 && *v1 == 1) { return true; }
        }
        false
    }

    pub fn max_equal_freq(nums: Vec<i32>) -> i32 {
        // cnt[num]: num 的出现次数；dic[f]: 出现次数为 f 的数字个数
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &nums { *cnt.entry(x).or_insert(0) += 1; }
        let mut dic: BTreeMap<i32, i32> = BTreeMap::new();
        for &c in cnt.values() { *dic.entry(c).or_insert(0) += 1; }

        let mut l = nums.len() as i32;
        // 从右往左逐个移除元素，第一个满足 okay() 的前缀长度即为答案
        for idx in (0..nums.len()).rev() {
            let num = nums[idx];
            if Self::okay(&dic) { return l; }
            let f = cnt[&num];
            let nv = dic[&f] - 1;      // dic[cnt[num]] -= 1
            if nv == 0 { dic.remove(&f); } else { dic.insert(f, nv); } // 归零则 pop
            cnt.insert(num, f - 1);
            if f - 1 > 0 { *dic.entry(f - 1).or_insert(0) += 1; }
            l -= 1;
            if Self::okay(&dic) { return l; }
        }
        0
    }
}
