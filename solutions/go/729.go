// 729. My Calendar I
package sol

type calNode struct {
	e     int
	s     int
	left  *calNode
	right *calNode
}

// MyCalendar 用二叉搜索树维护已预定的时间段。
type MyCalendar struct {
	root *calNode
}

// NewMyCalendar 初始化日历类，根节点初始为空。
func NewMyCalendar() *MyCalendar {
	return &MyCalendar{root: nil}
}

// bookHelper 辅助函数用于递归地在二叉树中预定时间。
// 返回是否成功预定，true 表示成功，false 表示失败。
func (this *MyCalendar) bookHelper(s, e int, node *calNode) bool {
	if s >= node.e {
		// 如果新预定在当前节点开始时间之后
		if node.right != nil {
			// 有右子节点则递归检查右子树
			return this.bookHelper(s, e, node.right)
		}
		// 没有右子节点，创建一个并返回成功标志
		node.right = &calNode{s: s, e: e}
		return true
	} else if e <= node.s {
		// 如果新预定在当前节点结束时间之前
		if node.left != nil {
			// 有左子节点则递归检查左子树
			return this.bookHelper(s, e, node.left)
		}
		// 没有左子节点，创建一个并返回成功标志
		node.left = &calNode{s: s, e: e}
		return true
	}
	return false // 时间冲突
}

// Book 预定时间，返回是否成功预定。
func (this *MyCalendar) Book(start int, end int) bool {
	if this.root == nil {
		// 如果根节点为空，初始化树并返回成功标志
		this.root = &calNode{s: start, e: end}
		return true
	}
	return this.bookHelper(start, end, this.root)
}
