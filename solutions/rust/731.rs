// 731. My Calendar Two
// MyCalendarTwo 用于管理双重预订的时间段。
pub struct MyCalendarTwo {
    // 已产生的重叠区间列表
    overlaps: Vec<(i32, i32)>,
    // 已预约的日程列表
    calendar: Vec<(i32, i32)>,
}

impl MyCalendarTwo {
    pub fn new() -> Self {
        MyCalendarTwo {
            overlaps: Vec::new(),
            calendar: Vec::new(),
        }
    }

    pub fn book(&mut self, start: i32, end: i32) -> bool {
        // 若新预定与已有重叠区间相交，说明会产生三重预订
        for &(i, j) in &self.overlaps {
            if start < j && end > i {
                return false;
            }
        }
        // 与现有日程相交则记录重叠区间
        for &(i, j) in &self.calendar {
            if start < j && end > i {
                self.overlaps.push((start.max(i), end.min(j)));
            }
        }
        self.calendar.push((start, end));
        true
    }
}
