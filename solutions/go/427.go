// 427. Construct Quad Tree
package sol

// Node 四叉树节点
type Node struct {
	Val         bool
	IsLeaf      bool
	TopLeft     *Node
	TopRight    *Node
	BottomLeft  *Node
	BottomRight *Node
}

// dfs 深度优先递归构建四叉树：边长为 1 时返回叶子；否则递归四个象限，
// 若四个子节点都是叶子且值相同则合并成一个叶子，否则返回非叶子节点
func construct(grid [][]int) *Node {
	if len(grid) > 0 {
		return dfs(grid, 0, 0, len(grid))
	}
	return nil
}

func dfs(grid [][]int, x, y, l int) *Node {
	if l == 1 {
		// 当前子区域只有一个元素，返回叶子结点
		return &Node{Val: grid[x][y] == 1, IsLeaf: true}
	}
	tLeft := dfs(grid, x, y, l/2)                // 左上
	tRight := dfs(grid, x, y+l/2, l/2)           // 右上
	bLeft := dfs(grid, x+l/2, y, l/2)            // 左下
	bRight := dfs(grid, x+l/2, y+l/2, l/2)       // 右下

	value := tLeft.Val || tRight.Val || bLeft.Val || bRight.Val // 当前子树的值

	if tLeft.IsLeaf && tRight.IsLeaf && bLeft.IsLeaf && bRight.IsLeaf &&
		tLeft.Val == tRight.Val && tLeft.Val == bLeft.Val && tLeft.Val == bRight.Val {
		// 所有子节点都是叶子且值相同，合并为一个叶子结点
		return &Node{Val: value, IsLeaf: true}
	}
	// 否则返回非叶子结点
	return &Node{Val: value, IsLeaf: false, TopLeft: tLeft, TopRight: tRight, BottomLeft: bLeft, BottomRight: bRight}
}
