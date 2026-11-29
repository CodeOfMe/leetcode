// 876. Middle of the Linked List
package sol

// ListNode 链表节点
type ListNode876 struct {
	Val  int
	Next *ListNode876
}

// middleNode 先统计节点数量，再移动 root 到中间位置
func middleNode(head *ListNode876) *ListNode876 {
	root, n := head, 0
	// 遍历链表统计节点数量
	for head != nil {
		head = head.Next
		n++
	}
	// 移动 root 到链表中间位置
	for i := 0; i < n/2; i++ {
		root = root.Next
	}
	return root
}
