// 284. Peeking Iterator
// Iterator 是评测提供的接口：判断是否有下一个 / 取下一个
interface Iterator {
    boolean hasNext();
    int next();
}

class PeekingIterator {
    // 提前缓存下一项，peek 只读不消费
    private Iterator it;
    private boolean has;
    private int num;

    // 初始化时先检查是否有下一项，并记录当前项
    public PeekingIterator(Iterator iterator) {
        this.it = iterator;
        this.has = iterator.hasNext();          // 检查是否还有下一个元素
        this.num = has ? iterator.next() : 0;   // 获取下一个元素
    }

    // 查看但不移除队首元素
    public int peek() {
        return num;
    }

    // 移除并返回当前项（即 peek 之后的下一项）
    public int next() {
        int n = num;
        has = it.hasNext();                     // 更新是否有下一个元素的状态
        if (has) num = it.next();               // 获取下一个元素
        return n;
    }

    // 检查是否还有未处理的元素
    public boolean hasNext() {
        return has;
    }
}
