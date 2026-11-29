// 25. Reverse Nodes in k-Group
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

func reverseKGroup(head *ListNode, k int) *ListNode {
	// 反转每 k 个节点的链表组，不足 k 个的尾部保持原序
	dummy := &ListNode{} // 虚拟头结点
	last := dummy        // last 指针
	cur := head          // 当前处理的起始节点

	for cur != nil {
		first := cur // 记录当前起始节点
		cnt := 1     // 计数器置为 1

		// 检查剩余是否达到 k 个节点
		for cnt < k && cur != nil {
			cur = cur.Next
			cnt++
		}

		if cnt == k && cur != nil { // 正好有 k 个节点
			cur = first
			var prev *ListNode // 初始化 prev 为 nil
			for i := 0; i < k; i++ { // 反转 k 个节点
				nextNode := cur.Next // 保存当前节点的下一个节点
				cur.Next = prev
				prev = cur
				cur = nextNode
			}
			last.Next = prev // 更新 last 和链表结构
			last = first
		} else {
			last.Next = first // 不足 k 个节点，直接连接
		}
	}
	return dummy.Next // 返回新的头结点
}
