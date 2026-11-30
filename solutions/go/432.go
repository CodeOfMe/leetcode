// 432. All O`one Data Structure
package sol

// allOneNode 节点：键、计数值、前后指针
type allOneNode struct {
	key    string
	value  int
	next   *allOneNode
	pre    *allOneNode
}

// AllOne 头尾哨兵双向链表 + 键到节点映射 + 每个计数值的首/尾节点映射
type AllOne struct {
	first map[int]*allOneNode // 小于等于当前值的第一个节点
	last  map[int]*allOneNode // 大于等于当前值的最后一个节点
	keys  map[string]*allOneNode
	head  *allOneNode
	tail  *allOneNode
}

// add 将节点插到 prev 之后
func (o *AllOne) add(prev, node *allOneNode) {
	node.pre = prev
	node.next = prev.next
	node.pre.next = node
	node.next.pre = node
}

// remove 从双向链表移除节点
func (o *AllOne) remove(node *allOneNode) {
	node.pre.next = node.next
	node.next.pre = node.pre
}

// process 移除节点前维护 first/last 映射
func (o *AllOne) process(node *allOneNode) {
	v := node.value
	if o.last[v] == node && node.pre.value != v {
		delete(o.first, v)
		delete(o.last, v)
	} else if o.first[v] == node {
		o.first[v] = node.next
	} else if o.last[v] == node {
		o.last[v] = node.pre
	}
}

// process2 重新插入并更新映射，d 为 +1 或 -1
func (o *AllOne) process2(node, prev *allOneNode, key string, d int) {
	if _, ok := o.keys[key]; ok {
		if n, ok := o.last[node.value+d]; ok {
			o.add(n, node)
		} else if n, ok := o.last[node.value]; ok {
			o.add(n, node)
		} else {
			o.add(prev, node)
		}
	} else if n, ok := o.last[1]; ok {
		node = &allOneNode{key: key, value: 0}
		o.add(n, node)
	} else {
		node = &allOneNode{key: key, value: 0}
		o.add(o.head, node)
	}
	node.value += d
	o.last[node.value] = node
	if _, ok := o.first[node.value]; !ok {
		o.first[node.value] = node
	}
	if _, ok := o.keys[key]; !ok {
		o.keys[key] = node
	}
}

// Constructor 初始化头尾哨兵节点
func AllOneConstructor() *AllOne {
	o := &AllOne{
		first: map[int]*allOneNode{},
		last:  map[int]*allOneNode{},
		keys:  map[string]*allOneNode{},
	}
	o.head = &allOneNode{value: -1}
	o.tail = &allOneNode{value: -1}
	o.head.next = o.tail
	o.tail.pre = o.head
	return o
}

func (o *AllOne) Inc(key string) {
	if node, ok := o.keys[key]; ok {
		prev := node.pre
		o.process(node)
		o.remove(node)
		o.process2(node, prev, key, 1)
	} else {
		o.process2(nil, nil, key, 1)
	}
}

func (o *AllOne) Dec(key string) {
	if node, ok := o.keys[key]; ok {
		prev := node.pre
		o.process(node)
		o.remove(node)
		if node.value != 1 {
			o.process2(node, prev, key, -1)
		} else {
			delete(o.keys, key)
		}
	}
}

func (o *AllOne) GetMaxKey() string {
	if o.tail.pre != o.head {
		return o.tail.pre.key
	}
	return ""
}

func (o *AllOne) GetMinKey() string {
	if o.head.next != o.tail {
		return o.head.next.key
	}
	return ""
}
