// 310. Minimum Height Trees
package sol

// Topological leaf-peeling: iteratively strip leaves, the last one or two remaining nodes are the optimal roots
func findMinHeightTrees(n int, edges [][]int) []int {
    if n == 1 {
        return []int{0}
    }

    // Build the adjacency table (using a set makes it convenient to remove neighbor nodes)
    adj := make([]map[int]bool, n)
    for i := range adj {
        adj[i] = map[int]bool{}
    }
    for _, e := range edges {
        adj[e[0]][e[1]] = true
        adj[e[1]][e[0]] = true
    }

    // Find all leaf nodes (degree is 1)
    leaves := []int{}
    for i := 0; i < n; i++ {
        if len(adj[i]) == 1 {
            leaves = append(leaves, i)
        }
    }

    for n > 2 {
        n -= len(leaves) // Update the node count
        newleaves := []int{}
        for _, i := range leaves {
            var j int
            for k := range adj[i] { // A leaf has only one neighbor node
                j = k
                break
            }
            delete(adj[i], j)
            delete(adj[j], i)
            if len(adj[j]) == 1 {
                newleaves = append(newleaves, j)
            }
        }
        leaves = newleaves
    }
    return leaves
}
