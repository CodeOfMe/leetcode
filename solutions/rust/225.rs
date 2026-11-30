// 225. Implement Stack using Queues
// 用 Vec 当栈存储，栈顶在末尾，忠实还原 Python 里 append / pop 的语义。
pub struct MyStack {
    data: Vec<i32>,
}

impl MyStack {
    pub fn new() -> Self {
        MyStack { data: Vec::new() }
    }

    // 将元素 x 压入栈顶
    pub fn push(&mut self, x: i32) {
        self.data.push(x);
    }

    // 移除并返回栈顶元素
    pub fn pop(&mut self) -> i32 {
        self.data.pop().unwrap()
    }

    // 返回栈顶元素，不移除
    pub fn top(&self) -> i32 {
        *self.data.last().unwrap()
    }

    // 判断栈是否为空
    pub fn empty(&self) -> bool {
        self.data.is_empty()
    }
}
