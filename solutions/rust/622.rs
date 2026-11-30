// 622. 设计循环队列
pub struct MyCircularQueue {
    data: Vec<i32>, // 定长数组
    cap: usize,     // 容量 k
    size: usize,    // 当前元素个数
    head: usize,    // 队头下标
}

impl MyCircularQueue {
    // 初始化循环队列，大小为 k。
    pub fn new(k: i32) -> Self {
        let k = k as usize;
        let n = if k == 0 { 1 } else { k };
        MyCircularQueue {
            data: vec![0; n],
            cap: k,
            size: 0,
            head: 0,
        }
    }

    // 向队尾插入一个元素，队列满则返回 false。
    pub fn en_queue(&mut self, value: i32) -> bool {
        if self.size < self.cap {
            let tail = (self.head + self.size) % self.cap;
            self.data[tail] = value;
            self.size += 1;
            true
        } else {
            false
        }
    }

    // 从队头删除一个元素，队列空则返回 false。
    pub fn de_queue(&mut self) -> bool {
        if self.size > 0 {
            self.head = (self.head + 1) % self.cap;
            self.size -= 1;
            true
        } else {
            false
        }
    }

    // 队头元素，空则 -1。
    pub fn front(&self) -> i32 {
        if self.is_empty() {
            -1
        } else {
            self.data[self.head]
        }
    }

    // 队尾元素，空则 -1。
    pub fn rear(&self) -> i32 {
        if self.is_empty() {
            -1
        } else {
            self.data[(self.head + self.size - 1) % self.cap]
        }
    }

    // 队列是否为空。
    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    // 队列是否已满。
    pub fn is_full(&self) -> bool {
        self.size == self.cap
    }
}
