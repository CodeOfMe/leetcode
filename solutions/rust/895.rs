// 895. Maximum Frequency Stack
use std::collections::HashMap;

// freq 记录每个元素当前频率，stacks 按频率分组，max_freq 为当前最大频率
struct FreqStack {
    freq: HashMap<i32, i32>,
    stacks: HashMap<i32, Vec<i32>>,
    max_freq: i32,
}

impl FreqStack {
    fn new() -> Self {
        FreqStack { freq: HashMap::new(), stacks: HashMap::new(), max_freq: 0 }
    }

    fn push(&mut self, x: i32) {
        let f = self.freq.entry(x).or_insert(0);
        *f += 1; // freq[x] += 1
        let f = *f;
        if f > self.max_freq {
            self.max_freq = f; // 更新最大频率
        }
        self.stacks.entry(f).or_insert_with(Vec::new).push(x);
    }

    fn pop(&mut self) -> i32 {
        let f = self.max_freq;
        let stk = self.stacks.get_mut(&f).unwrap();
        let num = stk.pop().unwrap(); // 弹出最大频率栈顶
        *self.freq.get_mut(&num).unwrap() -= 1;
        if stk.is_empty() {
            self.max_freq -= 1; // 该频率栈空则降频
        }
        num
    }
}
