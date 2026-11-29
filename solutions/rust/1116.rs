// 1116. Print Zero Even Odd
use std::sync::Mutex;
use std::sync::Condvar;

pub struct ZeroEvenOdd {
    n: i32,
    // flag: 0 -> zero, 1 -> odd, 2 -> even
    flag: Mutex<usize>,
    cv: Condvar,
    cur: Mutex<i32>,
}

impl ZeroEvenOdd {
    pub fn new(n: i32) -> Self {
        ZeroEvenOdd {
            n,
            flag: Mutex::new(0),
            cv: Condvar::new(),
            cur: Mutex::new(1),
        }
    }

    pub fn zero(&self, print_number: Box<dyn Fn(i32) + Send + 'static>) {
        for _ in 0..self.n {
            let mut f = self.flag.lock().unwrap();
            while *f != 0 {
                f = self.cv.wait(f).unwrap();
            }
            print_number(0);
            // 当前序号奇偶决定下一步走 odd 还是 even
            let cur = *self.cur.lock().unwrap();
            *f = if cur % 2 == 1 { 1 } else { 2 };
            self.cv.notify_all();
        }
    }

    pub fn even(&self, print_number: Box<dyn Fn(i32) + Send + 'static>) {
        for _ in 0..(self.n / 2) {
            let mut f = self.flag.lock().unwrap();
            while *f != 2 {
                f = self.cv.wait(f).unwrap();
            }
            let mut cur = self.cur.lock().unwrap();
            print_number(*cur);
            *cur += 1;
            *f = 0;
            self.cv.notify_all();
        }
    }

    pub fn odd(&self, print_number: Box<dyn Fn(i32) + Send + 'static>) {
        for _ in 0..(self.n / 2 + self.n % 2) {
            let mut f = self.flag.lock().unwrap();
            while *f != 1 {
                f = self.cv.wait(f).unwrap();
            }
            let mut cur = self.cur.lock().unwrap();
            print_number(*cur);
            *cur += 1;
            *f = 0;
            self.cv.notify_all();
        }
    }
}
