// 1115. Print FooBar Alternately
use std::sync::Mutex;
use std::sync::Condvar;

pub struct FooBar {
    n: i32,
    // flag = 0 轮到 foo，flag = 1 轮到 bar
    flag: Mutex<usize>,
    cv: Condvar,
}

impl FooBar {
    pub fn new(n: i32) -> Self {
        FooBar {
            n,
            flag: Mutex::new(0),
            cv: Condvar::new(),
        }
    }

    pub fn foo(&self, print_foo: Box<dyn Fn() + Send + 'static>) {
        for _ in 0..self.n {
            let mut f = self.flag.lock().unwrap();
            while *f != 0 {
                f = self.cv.wait(f).unwrap();
            }
            print_foo();
            *f = 1;
            self.cv.notify_all();
        }
    }

    pub fn bar(&self, print_bar: Box<dyn Fn() + Send + 'static>) {
        for _ in 0..self.n {
            let mut f = self.flag.lock().unwrap();
            while *f != 1 {
                f = self.cv.wait(f).unwrap();
            }
            print_bar();
            *f = 0;
            self.cv.notify_all();
        }
    }
}
