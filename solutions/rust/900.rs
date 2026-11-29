// 900. RLE Iterator

// it 为压缩序列逆序：it[len-1] 为第一段的 count，it[len-2] 为第一段的 value
struct RLEIterator {
    it: Vec<i32>,
    last: i32,
}

impl RLEIterator {
    fn new(a: Vec<i32>) -> Self {
        let mut it = a;
        it.reverse(); // A[::-1]
        RLEIterator { it, last: -1 }
    }

    fn next(&mut self, n: i32) -> i32 {
        let mut n = n;
        while let Some(&cnt) = self.it.last() {
            if cnt > n {
                break;
            }
            if cnt != 0 {
                self.last = self.it[self.it.len() - 2]; // 数量>0 时记录值
            }
            n -= cnt;
            self.it.pop(); // pop count
            self.it.pop(); // pop value
        }
        if n != 0 && !self.it.is_empty() {
            let sz = self.it.len();
            self.it[sz - 1] -= n; // 更新剩余解压次数
            self.last = self.it[sz - 2];
        }
        if self.it.is_empty() { -1 } else { self.last }
    }
}
