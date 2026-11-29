// 558. Intersection of Two Quad Trees
package sol

// 四叉树节点：Val/IsLeaf 为布尔，非叶子有四个子区域
type Node struct {
	Val         bool
	IsLeaf      bool
	TopLeft     *Node
	TopRight    *Node
	BottomLeft  *Node
	BottomRight *Node
}

// 递归求两棵四叉树的按位或交集：
// 若 q1 是叶子，返回 q1（其 Val 为真）否则 q2；q2 叶子同理；
// 否则递归四个象限，若结果都是叶子且值相同则合并成一个叶子
func intersect(quadTree1 *Node, quadTree2 *Node) *Node {
	if quadTree1.IsLeaf {
		if quadTree1.Val {
			return quadTree1
		}
		return quadTree2
	}
	if quadTree2.IsLeaf {
		if quadTree2.Val {
			return quadTree2
		}
		return quadTree1
	}
	tLeft := intersect(quadTree1.TopLeft, quadTree2.TopLeft)
	tRight := intersect(quadTree1.TopRight, quadTree2.TopRight)
	bLeft := intersect(quadTree1.BottomLeft, quadTree2.BottomLeft)
	bRight := intersect(quadTree1.BottomRight, quadTree2.BottomRight)

	if tLeft.IsLeaf && tRight.IsLeaf && bLeft.IsLeaf && bRight.IsLeaf &&
		tLeft.Val == tRight.Val && tLeft.Val == bLeft.Val && tLeft.Val == bRight.Val {
		// 合并为一个叶子节点
		return &Node{Val: tLeft.Val, IsLeaf: true}
	}
	// 非叶子节点
	return &Node{Val: false, IsLeaf: false, TopLeft: tLeft, TopRight: tRight, BottomLeft: bLeft, BottomRight: bRight}
}
