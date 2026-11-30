// 284. Peeking Iterator
package sol

// Iterator 是评测提供的接口：判断是否有下一个 / 取下一个
type Iterator interface {
    HasNext() bool
    Next() int
}

// PeekingIterator: 提前缓存下一项，Peek 只读不消费
type PeekingIterator struct {
    it   Iterator
    has  bool
    num  int
}

// Constructor 初始化时先检查是否有下一项，并记录当前项
func Constructor(iterator Iterator) *PeekingIterator {
    has := iterator.HasNext()          // 检查是否还有下一个元素
    num := 0
    if has {
        num = iterator.Next()          // 获取下一个元素
    }
    return &PeekingIterator{it: iterator, has: has, num: num}
}

// Peek 查看但不移除队首元素
func (p *PeekingIterator) Peek() int {
    return p.num
}

// Next 移除并返回当前项（即 peek 之后的下一项）
func (p *PeekingIterator) Next() int {
    n := p.num
    p.has = p.it.HasNext()             // 更新是否有下一个元素的状态
    if p.has {
        p.num = p.it.Next()            // 获取下一个元素
    }
    return n
}

// HasNext 检查是否还有未处理的元素
func (p *PeekingIterator) HasNext() bool {
    return p.has
}
