// 133. Clone Graph
package sol

// Node 是带 neighbors 列表的图节点，最小定义
type Node struct {
    Val       int
    Neighbors []*Node
}

// 用 map 记录 val -> 新节点，DFS 递归创建副本
func cloneGraph(node *Node) *Node {
    visited := map[int]*Node{}
    return dfs133(node, visited)
}

func dfs133(node *Node, visited map[int]*Node) *Node {
    if node != nil {
        if _, ok := visited[node.Val]; !ok {
            // 创建新节点并记录
            newNode := &Node{Val: node.Val, Neighbors: []*Node{}}
            visited[node.Val] = newNode
            // 递归地为所有邻居创建副本并设置邻居列表
            for _, n := range node.Neighbors {
                if c, ok := visited[n.Val]; ok {
                    newNode.Neighbors = append(newNode.Neighbors, c)
                } else {
                    newNode.Neighbors = append(newNode.Neighbors, dfs133(n, visited))
                }
            }
            return newNode
        }
    }
    return nil
}
