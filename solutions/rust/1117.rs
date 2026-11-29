// 1117. Building H2O
use std::sync::Mutex;
use std::sync::Condvar;

pub struct H2O {
    // h/o 记录已释放的氢、氧原子数，用于配对成水分子
    state: Mutex<(i32, i32)>,
    cv: Condvar,
}

impl H2O {
    pub fn new() -> Self {
        H2O {
            state: Mutex::new((0, 0)),
            cv: Condvar::new(),
        }
    }

    pub fn hydrogen(&self, release_hydrogen: Box<dyn Fn() + Send + 'static>) {
        let mut g = self.state.lock().unwrap();
        // 未配对的氢原子（h - 2*o）已达 2 时等待，避免一个分子出现多余氢
        while g.0 - 2 * g.1 >= 2 {
            g = self.cv.wait(g).unwrap();
        }
        release_hydrogen();
        g.0 += 1;
        self.cv.notify_all();
    }

    pub fn oxygen(&self, release_oxygen: Box<dyn Fn() + Send + 'static>) {
        let mut g = self.state.lock().unwrap();
        // 需要已有 2 个未配对氢才能释放氧
        while g.0 - 2 * g.1 < 2 {
            g = self.cv.wait(g).unwrap();
        }
        release_oxygen();
        g.1 += 1;
        self.cv.notify_all();
    }
}
