// 1114. Print in Order
use std::sync::Mutex;
use std::sync::Condvar;

pub struct Foo {
    // 状态标志，配合条件变量保证 first -> second -> third 顺序
    state: Mutex<usize>,
    cv: Condvar,
}

impl Foo {
    pub fn new() -> Self {
        Foo {
            state: Mutex::new(0),
            cv: Condvar::new(),
        }
    }

    pub fn first(&self, print_first: Box<dyn Fn() + Send + 'static>) {
        print_first();
        let mut s = self.state.lock().unwrap();
        *s = 1;
        self.cv.notify_all();
    }

    pub fn second(&self, print_second: Box<dyn Fn() + Send + 'static>) {
        let mut s = self.state.lock().unwrap();
        while *s < 1 {
            s = self.cv.wait(s).unwrap();
        }
        print_second();
        *s = 2;
        self.cv.notify_all();
    }

    pub fn third(&self, print_third: Box<dyn Fn() + Send + 'static>) {
        let mut s = self.state.lock().unwrap();
        while *s < 2 {
            s = self.cv.wait(s).unwrap();
        }
        print_third();
    }
}
