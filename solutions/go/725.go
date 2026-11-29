// 725. Split Linked List in Parts
package sol

type ListNode struct {
	Val  int
	Next *ListNode
}

// splitListToParts 计算链表节点总数并确定每部分的长度和剩余节点数。
//
// 参数 root: 链表头节点
// 参数 k: 分割后的最大数量
// 返回分割后的链表头节点列表
func splitListToParts(root *ListNode, k int) []*ListNode {
	n := 0
	node := root
	// 计算链表总长度
	for node != nil {
		n++
		node = node.Next
	}

	count := n / k // 每部分的基本长度
	residual := n % k // 剩余节点数，用于分配到前几部分

	i := 0
	ret := make([]*ListNode, k) // 初始化结果列表，大小为k
	prev := root
	for prev != nil && k > 0 {
		node = prev // 当前部分的起始节点
		leftover := count // 每个部分的基本长度计数器

		ret[i] = node // 将当前部分的头节点添加到结果列表中
		i++

		for node != nil && leftover > 1 { // 遍历当前部分，直到达到基本长度减一
			node = node.Next
			leftover--
		}

		if node != nil && count != 0 && residual > 0 {
			// 如果还有剩余节点且当前部分还未满，则继续分配一个节点
			node = node.Next
			residual--
		}

		next := (*ListNode)(nil)
		if node != nil {
			next = node.Next
		}
		prev = next // 更新prev指针，指向下一个部分的起始位置或nil
		if node != nil { // 断开当前部分与后续链表的连接
			node.Next = nil
		}

		k-- // 减少剩余的部分数量
	}

	return ret // 返回分割后的链表头节点列表
}
