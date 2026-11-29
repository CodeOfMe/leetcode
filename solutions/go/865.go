// 865. Smallest Subtree with all the Deepest Nodes
package sol

// TreeNode 二叉树节点（题面需要，在文件内定义）
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 用“值集合”忠实还原 Python 的两趟 DFS
type s865 struct {
    l       int
    nodes   map[int]bool
    res     *TreeNode
}

// 第一次 DFS：记录最大深度及该深度上所有节点值
func (s *s865) dfs(node *TreeNode, depth int) {
    if node != nil {
        if depth > s.l {
            s.nodes = map[int]bool{node.Val: true}
            s.l = depth
        } else if depth == s.l {
            s.nodes[node.Val] = true
        }
        s.dfs(node.Left, depth+1)
        s.dfs(node.Right, depth+1)
    }
}

// covers 判断 total 是否完全包含 deepest
func covers865(total, deepest map[int]bool) bool {
    for v := range deepest {
        if !total[v] {
            return false
        }
    }
    return true
}

// 第二次 DFS：返回子树里的值集合；覆盖全部最深值时记录答案并清空
func (s *s865) dfs2(node *TreeNode) map[int]bool {
    if node == nil {
        return map[int]bool{}
    }
    l := s.dfs2(node.Left)
    r := s.dfs2(node.Right)
    total := map[int]bool{}
    for v := range l {
        total[v] = true
    }
    for v := range r {
        total[v] = true
    }
    total[node.Val] = true
    if covers865(total, s.nodes) {
        s.res = node // 包含全部最深叶子的最小子树根
        return map[int]bool{}
    }
    return total
}

func subtreeWithAllDeepest(root *TreeNode) *TreeNode {
    s := &s865{nodes: map[int]bool{}}
    s.dfs(root, 0)
    s.dfs2(root)
    return s.res
}
