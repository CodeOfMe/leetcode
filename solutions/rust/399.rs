// 399. Evaluate Division
use std::collections::{HashMap, HashSet};

// 把变量看作节点、比值看作有向边，构图后从每个未访问变量出发做 DFS，
// 记录任意可达变量对的比值。忠实移植 Python 里 explore 的递归思路。

// 变量对用分隔符拼成字符串 key（变量名不含 \x01）
fn pair_key(a: &str, b: &str) -> String {
    let mut s = String::with_capacity(a.len() + b.len() + 1);
    s.push_str(a);
    s.push('\u{1}');
    s.push_str(b);
    s
}

impl Solution {
    // 递归查找两变量之间的比值。r 为当前路径乘积，q 为当前路径节点集合避免重复。
    fn explore(
        &self,
        x: &str,
        y: &str,
        r: f64,
        edges: &HashMap<String, HashSet<String>>,
        vals: &HashMap<String, f64>,
        results: &mut HashMap<String, f64>,
        q: &mut HashSet<String>,
    ) {
        results.insert(pair_key(x, y), r);
        let nbrs: Vec<String> = match edges.get(y) {
            Some(s) => s.iter().cloned().collect(),
            None => Vec::new(),
        };
        for z in nbrs {
            if !q.contains(&z) {
                let rr = r * vals[&pair_key(y, &z)];
                results.insert(pair_key(x, &z), rr);
                results.insert(pair_key(&z, x), 1.0 / rr);
                q.insert(z.clone());
                self.explore(x, &z, rr, edges, vals, results, q);
                q.remove(&z);
            }
        }
    }

    pub fn calc_equation(
        &self,
        equations: Vec<Vec<String>>,
        values: Vec<f64>,
        queries: Vec<Vec<String>>,
    ) -> Vec<f64> {
        let mut edges: HashMap<String, HashSet<String>> = HashMap::new(); // 邻接表（边集合）
        let mut vals: HashMap<String, f64> = HashMap::new();              // 比值字典
        let mut results: HashMap<String, f64> = HashMap::new();           // 结果存储
        let mut visited: HashSet<String> = HashSet::new();                // 已访问的节点集合

        // 构建图结构与比值字典
        for (i, eq) in equations.iter().enumerate() {
            let (a, b) = (&eq[0], &eq[1]);
            edges.entry(a.clone()).or_default().insert(b.clone());
            edges.entry(b.clone()).or_default().insert(a.clone());
            vals.insert(pair_key(a, b), values[i]);
            vals.insert(pair_key(b, a), 1.0 / values[i]);
        }

        // 遍历每个方程中的变量，对未访问者发起一次 explore
        for eq in &equations {
            for p in eq {
                if !visited.contains(p) {
                    visited.insert(p.clone());
                    let mut q: HashSet<String> = HashSet::new();
                    q.insert(p.clone());
                    self.explore(p, p, 1.0, &edges, &vals, &mut results, &mut q);
                }
            }
        }

        // 查询处理：不存在则返回 -1.0
        queries
            .iter()
            .map(|qq| results.get(&pair_key(&qq[0], &qq[1])).copied().unwrap_or(-1.0))
            .collect()
    }
}
