// 641. 设计循环双端队列
// 用循环数组实现双端队列：head 指向队首，count 记录当前元素个数
pub struct MyCircularDeque {
    arr: Vec<i32>,
    k: i32,
    head: usize,
    count: usize,
}

impl MyCircularDeque {
    pub fn new(k: i32) -> Self {
        MyCircularDeque {
            arr: vec![0; k as usize],
            k,
            head: 0,
            count: 0,
        }
    }

    pub fn insert_front(&mut self, value: i32) -> bool {
        if self.count == self.k as usize {
            return false;
        }
        let k = self.k as usize;
        self.head = (self.head + k - 1) % k;
        self.arr[self.head] = value;
        self.count += 1;
        true
    }

    pub fn insert_last(&mut self, value: i32) -> bool {
        if self.count == self.k as usize {
            return false;
        }
        let k = self.k as usize;
        self.arr[(self.head + self.count) % k] = value;
        self.count += 1;
        true
    }

    pub fn delete_front(&mut self) -> bool {
        if self.count == 0 {
            return false;
        }
        let k = self.k as usize;
        self.head = (self.head + 1) % k;
        self.count -= 1;
        true
    }

    pub fn delete_last(&mut self) -> bool {
        if self.count == 0 {
            return false;
        }
        self.count -= 1;
        true
    }

    pub fn get_front(&self) -> i32 {
        if self.count == 0 {
            return -1;
        }
        self.arr[self.head]
    }

    pub fn get_rear(&self) -> i32 {
        if self.count == 0 {
            return -1;
        }
        let k = self.k as usize;
        self.arr[(self.head + self.count - 1) % k]
    }

    pub fn is_empty(&self) -> bool {
        self.count == 0
    }

    pub fn is_full(&self) -> bool {
        self.count == self.k as usize
    }
}
