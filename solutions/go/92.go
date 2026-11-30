// 92. Reverse Linked List II
package sol

// ListNode 单链表节点
type ListNode struct {
	Val  int
	Next *ListNode
}

// 反转链表中第 m 到第 n 个节点（1-indexed），返回新的头结点
func reverseBetween(head *ListNode, m int, n int) *ListNode {
	// 虚拟头节点，方便处理边界情况
	dummy := &ListNode{Val: 0, Next: head}

	if m == n {
		return dummy.Next // 区间相同，无需反转
	}

	// 走到区间的前驱节点
	headLeft := dummy
	for i := 1; i < m; i++ {
		headLeft = headLeft.Next
	}

	// 区间头节点，反转后它会变成区间尾节点
	right := headLeft.Next

	// 头插法：把区间尾节点之后的节点逐个摘下来，插到区间头节点之前
	for i := m; i < n; i++ {
		nxt := right.Next
		right.Next = nxt.Next
		nxt.Next = headLeft.Next
		headLeft.Next = nxt
	}

	return dummy.Next
}
