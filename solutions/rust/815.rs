// 815. Bus Routes
use std::collections::{HashMap, HashSet};

impl Solution {
    // BFS 按“乘车次数”分层：travel 是当前层可达的站点集合，
    // 每扩展一层 travel_taken 加一；path 是站点 -> 线路索引 的邻接表。
    pub fn num_buses_to_destination(routes: Vec<Vec<i32>>, source: i32, target: i32) -> i32 {
        if source == target {
            return 0;
        }
        let mut path: HashMap<i32, Vec<usize>> = HashMap::new();
        for (i, route) in routes.iter().enumerate() {
            for &bus in route {
                path.entry(bus).or_default().push(i);
            }
        }

        let mut used: HashSet<usize> = HashSet::new();
        let mut travel: Vec<i32> = vec![source];
        let mut travel_taken = 0i32;
        while !travel.is_empty() {
            let mut new_travel: Vec<i32> = Vec::new();
            for bus in travel {
                if bus == target {
                    return travel_taken;
                }
                if let Some(route_idxs) = path.get(&bus) {
                    for &route in route_idxs {
                        if used.contains(&route) {
                            continue;
                        }
                        used.insert(route);
                        for &next_bus in &routes[route] {
                            if next_bus != bus {
                                new_travel.push(next_bus);
                            }
                        }
                    }
                }
            }
            travel_taken += 1;
            travel = new_travel;
        }
        -1
    }
}
