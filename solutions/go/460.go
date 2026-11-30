// 460. LFU Cache
package sol

// lfuNode 双向链表节点：键、值、频次，以及前驱/后继指针
type lfuNode struct {
	key, val, freq int
	next, pre      *lfuNode
}

// LFUCache 用双向链表 + 哈希表实现 O(1) LFU
type LFUCache struct {
	max      int                       // 最大容量
	cache    int                       // 当前缓存数量
	nodes    map[int]*lfuNode          // key -> 节点
	freqLast map[int]*lfuNode          // freq -> 该频次链表的尾部节点
	head     *lfuNode                  // 头哨兵
	tail     *lfuNode                  // 尾哨兵
}

// NewLFUCache 初始化头尾哨兵与字典
func NewLFUCache(capacity int) *LFUCache {
	c := &LFUCache{max: capacity, cache: 0,
		nodes: map[int]*lfuNode{}, freqLast: map[int]*lfuNode{}}
	c.head = &lfuNode{}
	c.tail = &lfuNode{}
	c.head.next = c.tail
	c.tail.pre = c.head
	return c
}

// changeFreq 更新节点频次并调整双向链表结构
func (c *LFUCache) changeFreq(node *lfuNode) {
	f := node.freq
	if c.freqLast[f] == node {
		if node.pre.freq == f {
			c.freqLast[f] = node.pre
		} else {
			delete(c.freqLast, f)
		}
	}
	if nxt, ok := c.freqLast[f+1]; ok {
		node.pre.next = node.next
		node.next.pre = node.pre
		node.pre = nxt
		node.next = node.pre.next
	} else if cur, ok := c.freqLast[f]; ok {
		node.pre.next = node.next
		node.next.pre = node.pre
		node.pre = cur
		node.next = node.pre.next
	}
	node.pre.next = node
	node.next.pre = node
	c.freqLast[f+1] = node
	node.freq++
}

// removeFirst 移除并淘汰最不常用的节点(头节点后继)
func (c *LFUCache) removeFirst() {
	node := c.head.next
	f := node.freq
	node.pre.next = node.next
	node.next.pre = node.pre
	delete(c.nodes, node.key)
	if c.freqLast[f] == node {
		delete(c.freqLast, f)
	}
	c.cache--
}

// Get 获取键对应值，命中则更新频次
func (c *LFUCache) Get(key int) int {
	if node, ok := c.nodes[key]; ok {
		c.changeFreq(node)
		return node.val
	}
	return -1
}

// Put 插入或更新键值对，超容量淘汰最不常用
func (c *LFUCache) Put(key int, value int) {
	if node, ok := c.nodes[key]; ok {
		c.changeFreq(node)
		node.val = value
	} else if c.max != 0 {
		if c.cache == c.max {
			c.removeFirst()
		}
		c.cache++
		newn := &lfuNode{key: key, val: value, freq: 1}
		if last, ok := c.freqLast[1]; ok {
			newn.pre = last
		} else {
			newn.pre = c.head
		}
		newn.next = newn.pre.next
		newn.pre.next = newn
		newn.next.pre = newn
		c.freqLast[1] = newn
		c.nodes[key] = newn
	}
}
