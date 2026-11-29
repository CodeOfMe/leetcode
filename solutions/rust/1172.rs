// 1172. Dinner Plate Stacks
use std::collections::BinaryHeap;
use std::cmp::Reverse;

// 仿 Python：l 为可 push 栈索引的最小堆，r 为可 pop 最大索引（用 Reverse 模拟最小堆，存 -index）。
pub struct DinnerPlates {
    c: usize,
    stacks: Vec<Vec<i32>>,
    l: BinaryHeap<Reverse<usize>>, // 可 push 栈索引最小堆
    r: BinaryHeap<Reverse<i32>>,    // 存 -index，最小堆得到最大 index
}

impl DinnerPlates {
    fn new(capacity: i32) -> Self {
        DinnerPlates {
            c: capacity as usize,
            stacks: Vec::new(),
            l: BinaryHeap::new(),
            r: BinaryHeap::new(),
        }
    }

    fn push(&mut self, val: i32) {
        if self.l.is_empty() {
            while let Some(&Reverse(neg)) = self.r.peek() {
                let idx = (-neg) as usize;
                if idx < self.stacks.len() && !self.stacks[idx].is_empty() {
                    break;
                }
                self.r.pop();
            }
            let i: usize = match self.r.peek() {
                Some(&Reverse(neg)) => (-neg) as usize + 1,
                None => 0,
            };
            self.stacks.push(vec![val]);
            self.r.push(Reverse(-(i as i32)));
            if self.stacks[i].len() < self.c {
                self.l.push(Reverse(i));
            }
        } else {
            let i = self.l.peek().unwrap().0;
            if self.stacks[i].is_empty() {
                self.r.push(Reverse(-(i as i32)));
            }
            self.stacks[i].push(val);
            if self.stacks[i].len() == self.c {
                self.l.pop();
            }
        }
    }

    fn pop_at_stack(&mut self, index: i32) -> i32 {
        let index = index as usize;
        if index < self.stacks.len() && !self.stacks[index].is_empty() {
            let ret = self.stacks[index].pop().unwrap();
            if self.stacks[index].len() == self.c - 1 {
                self.l.push(Reverse(index));
            }
            ret
        } else {
            -1
        }
    }

    fn pop(&mut self) -> i32 {
        while let Some(&Reverse(neg)) = self.r.peek() {
            let idx = (-neg) as usize;
            if idx < self.stacks.len() && !self.stacks[idx].is_empty() {
                break;
            }
            self.r.pop();
        }
        match self.r.peek() {
            Some(&Reverse(neg)) => self.pop_at_stack(-neg),
            None => -1,
        }
    }
}
