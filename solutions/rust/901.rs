// 901. Online Stock Span

// arr 价格序列，res 对应跨度
struct StockSpanner {
    arr: Vec<i32>,
    res: Vec<i32>,
}

impl StockSpanner {
    fn new() -> Self {
        StockSpanner { arr: Vec::new(), res: Vec::new() }
    }

    fn next(&mut self, price: i32) -> i32 {
        let span;
        if let Some(&last) = self.arr.last() {
            if last > price {
                span = 1; // 前一日更贵，跨度为 1
            } else {
                let mut i = self.arr.len() as i64 - 1;
                while i >= 0 {
                    if self.arr[i as usize] <= price && self.res[i as usize] != 0 {
                        i -= self.res[i as usize] as i64; // 跳过可合并前段
                    } else {
                        break;
                    }
                }
                span = self.arr.len() as i64 - i;
            }
        } else {
            span = 1; // 首日
        }
        self.arr.push(price);
        self.res.push(span as i32);
        span as i32
    }
}
