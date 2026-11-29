// 146. LRU Cache
package sol

// lruNode 双向链表节点
type lruNode struct {
	key, val int
	next     *lruNode
	pre      *lruNode
}

// LRUCache 用双向链表 + 哈希表实现 LRU 缓存
type LRUCache struct {
	dic     map[int]*lruNode
	n       int
	head    *lruNode
	tail    *lruNode
}

// remove 移除链表中的指定节点，并更新字典。
func (c *LRUCache) remove(node *lruNode) {
	node.pre.next, node.next.pre = node.next, node.pre
	delete(c.dic, node.key)
}

// add 将节点添加到链表尾部，并更新字典。
func (c *LRUCache) add(node *lruNode) {
	node.pre = c.tail.pre
	node.next = c.tail
	c.tail.pre.next = node
	c.tail.pre = node
	c.dic[node.key] = node
}

// Constructor 初始化头尾哨兵节点，用于双端链表实现缓存。
func Constructor(capacity int) *LRUCache {
	c := &LRUCache{dic: map[int]*lruNode{}, n: capacity}
	c.head = &lruNode{}
	c.tail = &lruNode{}
	c.head.next = c.tail
	c.tail.pre = c.head
	return c
}

// Get 获取键对应的值，并将该元素移动到链表末尾。
func (c *LRUCache) Get(key int) int {
	if node, ok := c.dic[key]; ok {
		c.remove(node)
		c.add(node)
		return node.val
	}
	return -1
}

// Put 插入新元素，若已存在则更新并移至末尾；超容量则淘汰最久未使用。
func (c *LRUCache) Put(key int, value int) {
	if node, ok := c.dic[key]; ok {
		c.remove(node)
	}
	node := &lruNode{key: key, val: value}
	c.add(node)
	if len(c.dic) > c.n {
		c.remove(c.head.next)
	}
}
