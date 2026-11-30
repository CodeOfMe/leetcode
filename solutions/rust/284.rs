// 284. Peeking Iterator
// SourceIterator 是评测提供的迭代器接口：判断是否有下一个 / 取下一个
trait SourceIterator {
    fn has_next(&mut self) -> bool;
    fn next(&mut self) -> i32;
}

// PeekingIterator: 提前缓存下一项，peek 只读不消费
struct PeekingIterator {
    it: Box<dyn SourceIterator>,
    has: bool,
    num: i32,
}

impl PeekingIterator {
    // 初始化时先检查是否有下一项，并记录当前项
    fn new(iterator: Box<dyn SourceIterator>) -> Self {
        let mut it = iterator;
        let has = it.has_next();              // 检查是否还有下一个元素
        let num = if has { it.next() } else { 0 }; // 获取下一个元素
        PeekingIterator { it, has, num }
    }

    // 查看但不移除队首元素
    fn peek(&self) -> i32 {
        self.num
    }

    // 移除并返回当前项（即 peek 之后的下一项）
    fn next(&mut self) -> i32 {
        let n = self.num;
        self.has = self.it.has_next();        // 更新是否有下一个元素的状态
        if self.has {
            self.num = self.it.next();        // 获取下一个元素
        }
        n
    }

    // 检查是否还有未处理的元素
    fn has_next(&self) -> bool {
        self.has
    }
}
