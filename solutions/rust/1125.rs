// 1125. The Smallest Sufficient Team
use std::collections::HashMap;

impl Solution {
    pub fn smallest_sufficient_team(req_skills: Vec<String>, people: Vec<Vec<String>>) -> Vec<i32> {
        let n = req_skills.len();
        let mut key: HashMap<&str, usize> = HashMap::new(); // 技能 -> 索引
        for (i, v) in req_skills.iter().enumerate() {
            key.insert(v.as_str(), i);
        }
        let mut dp: HashMap<usize, Vec<usize>> = HashMap::new(); // 技能集 -> 人员集合
        dp.insert(0, vec![]);
        for (i, p) in people.iter().enumerate() {
            let mut his = 0usize; // 当前人的技能状态
            for skill in p {
                if let Some(&k) = key.get(skill.as_str()) {
                    his |= 1 << k;
                }
            }
            // 快照当前 dp 的键，避免边遍历边修改
            let cur: Vec<usize> = dp.keys().cloned().collect();
            for skill_set in cur {
                let need = dp.get(&skill_set).unwrap().clone();
                let with_him = skill_set | his;
                if with_him == skill_set {
                    continue;
                }
                match dp.get(&with_him) {
                    Some(old) if old.len() <= need.len() + 1 => {}
                    _ => {
                        let mut v = need.clone();
                        v.push(i);
                        dp.insert(with_him, v);
                    }
                }
            }
        }
        let full = (1usize << n) - 1;
        dp.get(&full).unwrap().iter().map(|&x| x as i32).collect()
    }
}
