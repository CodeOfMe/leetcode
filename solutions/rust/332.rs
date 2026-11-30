// 332. Reconstruct Itinerary
use std::collections::HashMap;

impl Solution {
    pub fn find_itinerary(tickets: Vec<Vec<String>>) -> Vec<String> {
        // 用排序后的 Vec 模拟最小堆，贪心取字典序最小目的地
        let mut graph: HashMap<String, Vec<String>> = HashMap::new();
        for t in &tickets {
            graph.entry(t[0].clone()).or_default().push(t[1].clone());
        }
        for v in graph.values_mut() {
            v.sort();
        }

        let mut stack: Vec<String> = vec!["JFK".to_string()];
        let mut reached: Vec<String> = Vec::new();
        while let Some(cur) = stack.last().cloned() {
            let has = graph.get(&cur).map_or(false, |v| !v.is_empty());
            if has {
                let next = graph.get_mut(&cur).unwrap().remove(0);
                stack.push(next);
            } else {
                reached.push(stack.pop().unwrap());
            }
        }
        reached.reverse();
        reached
    }
}
