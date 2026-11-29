// 24. Swap Nodes in Pairs
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

func swapPairs(head *ListNode) *ListNode {
	// 交换链表中每两个相邻节点（递归实现）
	if head == nil || head.Next == nil {
		return head // 链表为空或只有一个节点，直接返回
	}

	first := head.Next          // 第一个要交换的节点
	second := head              // 当前节点
	second.Next = swapPairs(first.Next) // 递归处理下一个 pair
	first.Next = second         // 完成当前 pair 的交换

	return first // 返回新的头节点
}
