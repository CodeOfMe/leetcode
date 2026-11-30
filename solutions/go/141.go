// 141. Linked List Cycle
package sol

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

// hasCycle 判断链表中是否存在环：快慢指针，慢走一步、快走两步，相遇则有环
func hasCycle(head *ListNode) bool {
	// 慢指针从头开始，快指针从第二个节点开始（若为空则为 nil）
	slow := head
	fast := (*ListNode)(nil)
	if head != nil {
		fast = head.Next
	}

	for slow != nil && fast != nil {
		if slow == fast {
			return true // 快慢相遇，存在环
		}
		slow = slow.Next
		if fast.Next != nil {
			fast = fast.Next.Next
		} else {
			fast = nil
		}
	}
	// 结束循环后未发现快慢相遇，说明无环
	return false
}
