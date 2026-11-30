// 886. Possible Bipartition
use std::collections::{HashMap, HashSet};

// group 记录分组，disliked 为不喜欢邻接集合
impl Solution {
    // 尝试把 node 划分到组 p，冲突返回 false（递归 merge）
    fn merge(
        node: i32,
        p: i32,
        group: &mut Vec<i32>,
        disliked: &HashMap<i32, HashSet<i32>>,
    ) -> bool {
        group[node as usize] = p;
        if let Some(set) = disliked.get(&node) {
            for &v in set {
                // v 已同组，或未划分且递归划分失败
                if group[v as usize] == p
                    || (group[v as usize] == v && !Self::merge(v, -p, group, disliked))
                {
                    return false;
                }
            }
        }
        true
    }

    pub fn possible_bipartition(n: i32, dislikes: Vec<Vec<i32>>) -> bool {
        let nn = n as usize;
        // 初始化分组列表与不喜欢关系图
        let mut group: Vec<i32> = (0..=(nn as i32)).collect();
        let mut disliked: HashMap<i32, HashSet<i32>> = HashMap::new();
        for d in &dislikes {
            let (a, b) = (d[0], d[1]);
            disliked.entry(a).or_default().insert(b);
            disliked.entry(b).or_default().insert(a);
        }
        // 依次尝试给每个未划分节点分组
        for i in 1..=nn {
            if group[i] == i as i32 && !Self::merge(i as i32, 2001, &mut group, &disliked) {
                return false;
            }
        }
        true
    }
}
