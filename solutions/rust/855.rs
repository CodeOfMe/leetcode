// 855. Exam Room
// 用有序 Vec 维护已占座位（保持升序），与 Python 版本一致的线性扫描策略
pub struct ExamRoom {
    seated: Vec<i32>,
    n: i32,
}

impl ExamRoom {
    fn new(n: i32) -> Self {
        ExamRoom { seated: Vec::new(), n: n - 1 }
    }

    fn seat(&mut self) -> i32 {
        if self.seated.is_empty() {
            self.seated.push(0);
            return 0;
        }

        let mut mx = 0;
        let mut ind = 0;

        // 遍历相邻已占座位，找中间空位的最大距离
        for i in 1..self.seated.len() {
            let l = self.seated[i - 1];
            let r = self.seated[i];
            if (r - l) / 2 > mx {
                mx = (r - l) / 2;
                ind = l + mx;
            }
        }

        // 检查右端空位
        if self.seated[self.seated.len() - 1] != self.n && self.n - self.seated[self.seated.len() - 1] > mx {
            mx = self.n - self.seated[self.seated.len() - 1];
            ind = self.n;
        }

        // 检查左端空位
        if self.seated[0] >= mx {
            mx = self.seated[0];
            ind = 0;
        }
        let _ = mx;

        // 插入并保持升序（等价于 Python 的 append + sort）
        let pos = self.seated.partition_point(|&x| x <= ind);
        self.seated.insert(pos, ind);
        ind
    }

    fn leave(&mut self, p: i32) {
        if let Some(pos) = self.seated.iter().position(|&x| x == p) {
            self.seated.remove(pos);
        }
    }
}
