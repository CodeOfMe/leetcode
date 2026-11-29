// 1169. Invalid Transactions
use std::collections::{HashMap, HashSet};

impl Solution {
    // 非法：金额 > 1000，或与同名其它交易时间差 <=60 且城市不同。
    // 仿 Python：按时间排序处理，维护每个 name 的历史索引列表，倒序回看近 60 分钟。
    pub fn invalid_transactions(transactions: Vec<String>) -> Vec<String> {
        let n = transactions.len();
        // 拆字段：name, time, amount, city
        let recs: Vec<(String, String, String, String)> = transactions.iter().map(|t| {
            let p: Vec<&str> = t.split(',').collect();
            (p[0].to_string(), p[1].to_string(), p[2].to_string(), p[3].to_string())
        }).collect();
        let mut order: Vec<usize> = (0..n).collect();
        order.sort_by_key(|&i| recs[i].1.parse::<i32>().unwrap());
        let mut ret: HashSet<String> = HashSet::new();
        let mut last: HashMap<&str, Vec<usize>> = HashMap::new();
        for &idx in &order {
            let (nm, tm, amt, ct) = &recs[idx];
            if amt.parse::<i32>().unwrap() > 1000 {
                ret.insert(format!("{},{},{},{}", nm, tm, amt, ct));
            }
            let tmi = tm.parse::<i32>().unwrap();
            let mut push_new = true;
            if let Some(v) = last.get_mut(nm.as_str()) {
                let mut t = v.len() as i64 - 1;
                while t >= 0 {
                    let j = v[t as usize];
                    if tmi - recs[j].1.parse::<i32>().unwrap() > 60 { break; }
                    if ct != &recs[j].3 {
                        ret.insert(format!("{},{},{},{}", nm, recs[j].1, recs[j].2, recs[j].3));
                        ret.insert(format!("{},{},{},{}", nm, tm, amt, ct));
                    }
                    t -= 1;
                }
                v.push(idx);
                push_new = false;
            }
            if push_new {
                last.insert(nm.as_str(), vec![idx]);
            }
        }
        ret.into_iter().collect()
    }
}
