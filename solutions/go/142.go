// 142. Linked List Cycle II
package sol

// ListNode 单链表节点定义
type ListNode struct {
	Val  int
	Next *ListNode
}

// detectCycle 检测链表是否存在环并找到入环点
func detectCycle(head *ListNode) *ListNode {
	// 快慢指针和根节点指针都指向头节点
	fast, slow, root := head, head, head

	// 使用快慢指针法查找相遇点
	for fast != nil && fast.Next != nil {
		slow = slow.Next        // 慢指针每次移动一步
		fast = fast.Next.Next   // 快指针每次移动两步
		if slow == fast {       // 快慢相遇说明存在环
			// 重新定位根节点到头节点，root 与 slow 同速前进直到相遇
			for root != slow {
				root = root.Next
				slow = slow.Next
			}
			return root // 入环点
		}
	}
	return nil // 没有环
}
