// 721. Accounts Merge
use std::collections::{HashMap, HashSet};

impl Solution {
    // 邻接表 + DFS：把同一账户里的邮箱连成边，连通分量即同一人。
    fn explore(mail: &String, edges: &HashMap<String, Vec<String>>,
               visited: &mut HashSet<String>, q: &mut Vec<String>) {
        q.push(mail.clone());
        visited.insert(mail.clone());
        if let Some(nei) = edges.get(mail) {
            for v in nei {
                if !visited.contains(v) {
                    Self::explore(v, edges, visited, q);
                }
            }
        }
    }

    pub fn accounts_merge(accounts: Vec<Vec<String>>) -> Vec<Vec<String>> {
        let mut edges: HashMap<String, Vec<String>> = HashMap::new();
        let mut visited: HashSet<String> = HashSet::new();
        let mut res: Vec<Vec<String>> = Vec::new();

        for acc in &accounts {
            // 首个元素是名字，其余是邮箱；相邻不同邮箱之间连边
            for i in 1..acc.len().saturating_sub(1) {
                if acc[i] != acc[i + 1] {
                    edges.entry(acc[i].clone()).or_default().push(acc[i + 1].clone());
                    edges.entry(acc[i + 1].clone()).or_default().push(acc[i].clone());
                }
            }
        }

        for acc in &accounts {
            if !visited.contains(&acc[1]) {
                let mut q: Vec<String> = Vec::new();
                Self::explore(&acc[1], &edges, &mut visited, &mut q);
                q.sort();
                let mut row = Vec::new();
                row.push(acc[0].clone());
                row.extend(q);
                res.push(row);
            }
        }
        res
    }
}
