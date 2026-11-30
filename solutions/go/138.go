// 138. Copy List with Random Pointer
package sol

// Node 带 random 指针的链表节点，自行给出最小定义
type Node struct {
	Val    int
	Next   *Node
	Random *Node
}

// copyRandomList 复制随机链表：用字典存储新旧节点映射，便于快速查找
func copyRandomList(head *Node) *Node {
	// 使用字典存储新旧节点的映射关系，懒创建新节点
	dic := map[*Node]*Node{}
	dic[nil] = nil // 处理空指针情况

	// 遍历原链表构建新的链表结构
	n := head
	for n != nil {
		// 懒创建：若 n 对应的新节点不存在则新建一个空节点
		if _, ok := dic[n]; !ok {
			dic[n] = &Node{Val: 0}
		}
		// 设置新节点的值、next 和 random 属性
		dic[n].Val = n.Val
		if _, ok := dic[n.Next]; !ok {
			if n.Next != nil {
				dic[n.Next] = &Node{Val: 0}
			} else {
				dic[n.Next] = nil
			}
		}
		dic[n].Next = dic[n.Next]
		if _, ok := dic[n.Random]; !ok {
			if n.Random != nil {
				dic[n.Random] = &Node{Val: 0}
			} else {
				dic[n.Random] = nil
			}
		}
		dic[n].Random = dic[n.Random]
		n = n.Next
	}
	return dic[head] // 返回复制后的链表头节点
}
