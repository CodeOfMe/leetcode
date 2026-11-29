// 863. All Nodes Distance K in Binary Tree
use std::collections::HashMap;
use std::collections::HashSet;

impl Solution {
    // 构建无向邻接表：把每个节点编号为整数索引，父子双向连边
    // 返回遍历到的节点数（即下一个可用索引）
    fn build(
        node: Option<&Box<TreeNode>>,
        idx: i64,
        adj: &mut HashMap<i64, Vec<i64>>,
        vals: &mut HashMap<i64, i32>,
    ) {
        if let Some(n) = node {
            vals.insert(idx, n.val);
            if let Some(l) = n.left.as_ref() {
                let li = idx * 2 + 1;
                adj.entry(idx).or_default().push(li);
                adj.entry(li).or_default().push(idx);
                Self::build(Some(l), li, adj, vals);
            }
            if let Some(r) = n.right.as_ref() {
                let ri = idx * 2 + 2;
                adj.entry(idx).or_default().push(ri);
                adj.entry(ri).or_default().push(idx);
                Self::build(Some(r), ri, adj, vals);
            }
        }
    }

    // DFS 查找距离为 K 的节点，d 为当前深度，visited 做回溯标记
    fn dfs2(
        idx: i64,
        d: i32,
        k: i32,
        adj: &HashMap<i64, Vec<i64>>,
        vals: &HashMap<i64, i32>,
        visited: &mut HashSet<i64>,
        res: &mut Vec<i32>,
    ) {
        if d < k {
            visited.insert(idx);
            if let Some(nb) = adj.get(&idx) {
                for &v in nb {
                    if !visited.contains(&v) {
                        Self::dfs2(v, d + 1, k, adj, vals, visited, res);
                    }
                }
            }
            visited.remove(&idx); // 回溯
        } else {
            res.push(*vals.get(&idx).unwrap()); // 深度等于 K，收集节点值
        }
    }

    // 返回所有与 target 距离为 K 的节点值
    // 由于本仓库的 TreeNode 用 Box 持有，target 按节点值匹配定位
    pub fn distance_k(root: Option<Box<TreeNode>>, target: Option<Box<TreeNode>>, k: i32) -> Vec<i32> {
        let mut adj: HashMap<i64, Vec<i64>> = HashMap::new();
        let mut vals: HashMap<i64, i32> = HashMap::new();
        Self::build(root.as_ref(), 0, &mut adj, &mut vals);
        let mut res: Vec<i32> = Vec::new();
        // 按值找到 target 对应的索引（本题节点值互不相同）
        let target_idx = match &target {
            Some(t) => vals.iter().find(|(_, &v)| v == t.val).map(|(&i, _)| i),
            None => None,
        };
        if let Some(ti) = target_idx {
            let mut visited: HashSet<i64> = HashSet::new();
            Self::dfs2(ti, 0, k, &adj, &vals, &mut visited, &mut res);
        }
        res
    }
}
