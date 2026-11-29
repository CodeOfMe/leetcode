// 1146. Snapshot Array
struct SnapshotArray {
    s: i32,                 // 当前快照序列号
    arr: Vec<Vec<(i32, i32)>>, // 每个位置一串 (时间戳, 值)
}

impl SnapshotArray {
    fn new(length: i32) -> Self {
        // 每个位置初始 [0,0]
        let arr = vec![vec![(0i32, 0i32)]; length as usize];
        SnapshotArray { s: 0, arr }
    }

    fn set(&mut self, index: i32, val: i32) {
        let c = &mut self.arr[index as usize];
        if self.s == c.last().unwrap().0 {
            c.last_mut().unwrap().1 = val; // 同时间戳则更新
        } else {
            c.push((self.s, val));
        }
    }

    fn snap(&mut self) -> i32 {
        self.s += 1;
        self.s - 1
    }

    fn get(&self, index: i32, snap_id: i32) -> i32 {
        let c = &self.arr[index as usize];
        // bisect_left(c, snap_id)：第一个时间戳 >= snap_id 的位置
        let mut lo = 0usize;
        let mut hi = c.len();
        while lo < hi {
            let m = (lo + hi) / 2;
            if c[m].0 < snap_id {
                lo = m + 1;
            } else {
                hi = m;
            }
        }
        let mut i = lo;
        if i < c.len() && c[i].0 > snap_id {
            i -= 1; // 实际值在前一个位置
        }
        c[i].1
    }
}
