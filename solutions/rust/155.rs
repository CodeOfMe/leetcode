// 155. 最小栈
// 每个元素附带压入该元素时的栈内最小值, 即可 O(1) 取最小。
pub struct MinStack {
    data: Vec<(i32, i32)>,
}

impl MinStack {
    pub fn new() -> Self {
        MinStack { data: Vec::new() }
    }

    pub fn push(&mut self, val: i32) {
        let min = match self.data.last() {
            Some(&(_, m)) => val.min(m),
            None => val,
        };
        self.data.push((val, min));
    }

    pub fn pop(&mut self) {
        self.data.pop();
    }

    pub fn top(&self) -> i32 {
        self.data.last().unwrap().0
    }

    pub fn get_min(&self) -> i32 {
        self.data.last().unwrap().1
    }
}
