// 310. Minimum Height Trees
use std::collections::HashSet;

impl Solution {
    // Topological leaf-peeling: iteratively strip leaves, the last one or two remaining nodes are the optimal roots
    pub fn find_min_height_trees(n: i32, edges: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        if n == 1 {
            return vec![0];
        }

        // Build the adjacency table (using a set makes it convenient to remove neighbor nodes)
        let mut adj: Vec<HashSet<usize>> = vec![HashSet::new(); n];
        for e in &edges {
            let a = e[0] as usize;
            let b = e[1] as usize;
            adj[a].insert(b);
            adj[b].insert(a);
        }

        // Find all leaf nodes (degree is 1)
        let mut leaves: Vec<usize> = (0..n).filter(|&i| adj[i].len() == 1).collect();

        let mut remaining = n;
        while remaining > 2 {
            remaining -= leaves.len(); // Update the node count
            let mut newleaves: Vec<usize> = Vec::new();
            for &i in &leaves {
                let j = *adj[i].iter().next().unwrap(); // A leaf has only one neighbor node
                adj[i].remove(&j);
                adj[j].remove(&i);
                if adj[j].len() == 1 {
                    newleaves.push(j);
                }
            }
            leaves = newleaves;
        }

        leaves.into_iter().map(|i| i as i32).collect()
    }
}
