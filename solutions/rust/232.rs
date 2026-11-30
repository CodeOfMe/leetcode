// 232. Implement Queue using Stacks
// 用 Vec 当存储，队首在前，忠实还原 Python 里 append / pop(0) 的语义。
pub struct MyQueue {
    data: Vec<i32>,
    head: usize,
}

impl MyQueue {
    pub fn new() -> Self {
        MyQueue { data: Vec::new(), head: 0 }
    }

    // 将元素 x 添加到队列末尾
    pub fn push(&mut self, x: i32) {
        self.data.push(x);
    }

    // 移除并返回队列前端的元素
    pub fn pop(&mut self) -> i32 {
        let front = self.data[self.head];
        self.head += 1;
        front
    }

    // 返回队列前端的元素，不移除它
    pub fn peek(&self) -> i32 {
        self.data[self.head]
    }

    // 检查队列是否为空
    pub fn empty(&self) -> bool {
        self.head == self.data.len()
    }
}
