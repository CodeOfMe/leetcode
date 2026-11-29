// 599. Minimum Index Sum of Two Lists
use std::collections::HashMap;

impl Solution {
    pub fn find_restaurant(list1: Vec<String>, list2: Vec<String>) -> Vec<String> {
        // 建立 list2 索引
        let mut idx2: HashMap<&str, usize> = HashMap::new();
        for (j, s) in list2.iter().enumerate() {
            idx2.insert(s.as_str(), j);
        }
        // 存储公共餐厅及其索引和
        let mut dic: HashMap<&str, i64> = HashMap::new();
        for (i, s) in list1.iter().enumerate() {
            if let Some(&j) = idx2.get(s.as_str()) {
                dic.insert(s.as_str(), (i + j) as i64);
            }
        }

        // 找到最小索引和
        let min_index_sum = dic.values().copied().min().unwrap();
        dic.into_iter()
            .filter(|&(_, v)| v == min_index_sum)
            .map(|(k, _)| k.to_string())
            .collect()
    }
}
