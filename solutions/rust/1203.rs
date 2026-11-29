// 1203. Sort Items by Groups Respecting Dependencies
use std::collections::{HashMap, HashSet};

impl Solution {
    // Kahn 拓扑排序；返回排序结果，若成环返回空
    fn topo_sort(points: &Vec<i32>, pre: &mut HashMap<i32, HashSet<i32>>,
                 suc: &HashMap<i32, Vec<i32>>) -> Vec<i32> {
        let mut order: Vec<i32> = Vec::new();
        let mut sources: Vec<i32> = Vec::new();
        for &p in points {
            if pre.get(&p).map_or(true, |s| s.is_empty()) {
                sources.push(p);
            }
        }
        while let Some(s) = sources.pop() {
            order.push(s);
            if let Some(sucs) = suc.get(&s) {
                for &u in sucs {
                    if let Some(pu) = pre.get_mut(&u) {
                        pu.remove(&s);
                        if pu.is_empty() {
                            sources.push(u);
                        }
                    }
                }
            }
        }
        if order.len() != points.len() {
            return Vec::new();
        }
        order
    }

    pub fn sort_items(n: i32, mut m: i32, mut group: Vec<i32>, before_items: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        // 给未分组物品分配新组号
        for i in 0..n {
            if group[i] == -1 {
                group[i] = m;
                m += 1;
            }
        }

        let mut group2item: HashMap<i32, Vec<i32>> = HashMap::new();
        for i in 0..n {
            group2item.entry(group[i]).or_default().push(i as i32);
        }

        // 组间图 g_pre/g_suc，组内物品图 t_pre/t_suc
        let mut g_pre: HashMap<i32, HashSet<i32>> = HashMap::new();
        let mut g_suc: HashMap<i32, Vec<i32>> = HashMap::new();
        let mut t_pre: HashMap<i32, HashSet<i32>> = HashMap::new();
        let mut t_suc: HashMap<i32, Vec<i32>> = HashMap::new();
        for i in 0..n {
            g_pre.entry(group[i]).or_default();
            t_pre.entry(i as i32).or_default();
        }
        for i in 0..n {
            for &j in &before_items[i] {
                if group[i] == group[j as usize] {
                    t_pre.get_mut(&(i as i32)).unwrap().insert(j);
                    t_suc.entry(j).or_default().push(i as i32);
                } else {
                    g_pre.get_mut(&group[i]).unwrap().insert(group[j as usize]);
                    g_suc.entry(group[j as usize]).or_default().push(group[i]);
                }
            }
        }

        // 先对组拓扑排序
        let all_groups: Vec<i32> = group2item.keys().cloned().collect();
        let groups_order = Self::topo_sort(&all_groups, &mut g_pre, &g_suc);
        if groups_order.len() != all_groups.len() {
            return Vec::new();
        }

        // 再对每个组内物品拓扑排序
        let mut t_order: Vec<i32> = Vec::new();
        for &g in &groups_order {
            let items = group2item.get(&g).unwrap().clone();
            let i_order = Self::topo_sort(&items, &mut t_pre, &t_suc);
            if i_order.len() != items.len() {
                return Vec::new();
            }
            t_order.extend(i_order);
        }
        if t_order.len() != n {
            return Vec::new();
        }
        t_order
    }
}
