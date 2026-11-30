// 352. Data Stream as Disjoint Intervals
use std::collections::HashSet;

// 忠实还原 Python 版：维护排序的 starts/ends（首尾放哨兵对应 ±inf），
// 外加 used 集合去重。add_num 用二分定位插入位置并按相邻关系合并区间。
struct SummaryRanges {
    starts: Vec<i32>,
    ends: Vec<i32>,
    used: HashSet<i32>,
}

impl SummaryRanges {
    fn new() -> Self {
        SummaryRanges {
            starts: vec![i32::MIN, i32::MAX],
            ends: vec![i32::MIN, i32::MAX],
            used: HashSet::new(),
        }
    }

    // 返回 starts 中第一个 >= val 的下标
    fn bisect_left(&self, val: i32) -> usize {
        let mut lo = 0usize;
        let mut hi = self.starts.len();
        while lo < hi {
            let m = (lo + hi) / 2;
            if self.starts[m] < val {
                lo = m + 1;
            } else {
                hi = m;
            }
        }
        lo
    }

    fn add_num(&mut self, val: i32) {
        if self.used.contains(&val) {
            return;
        }
        self.used.insert(val);
        let i = self.bisect_left(val) - 1;
        if self.ends[i] + 1 == val && val + 1 == self.starts[i + 1] {
            // val 填补两个区间之间的间隙，合并
            self.starts.remove(i + 1);
            self.ends.remove(i);
        } else if self.ends[i] + 1 == val {
            self.ends[i] += 1; // 紧邻当前区间结束点
        } else if self.starts[i + 1] == val + 1 {
            self.starts[i + 1] -= 1; // 紧邻下一个区间起始点
        } else if val > self.ends[i] {
            // 独立新区间，插入到 i+1
            self.starts.insert(i + 1, val);
            self.ends.insert(i + 1, val);
        }
    }

    fn get_intervals(&self) -> Vec<Vec<i32>> {
        let mut res = Vec::new();
        for i in 1..self.starts.len() - 1 {
            // 去掉首尾哨兵
            res.push(vec![self.starts[i], self.ends[i]]);
        }
        res
    }
}
