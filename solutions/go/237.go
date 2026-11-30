// 237. Delete Node in a Linked List
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

// deleteNode 删除链表中的节点：把当前节点的值设为下一节点的值，然后跳过下一节点，
// 相当于移除了下一节点（无法访问前驱节点时的经典做法）。
func deleteNode(node *ListNode) {
	node.Val = node.Next.Val     // 将当前节点值设为下一节点值
	node.Next = node.Next.Next   // 跳过下一节点，直接指向后继节点
}
