// 630. Course Schedule III
use std::collections::BinaryHeap;

impl Solution {
    // 最多能完成的课程数：按结束时间排序，贪心 + 大顶堆。
    // 每次加入当前课程时长；若总时长超过该课程结束时间，则移除时长最大的一门。
    pub fn schedule_course(mut courses: Vec<Vec<i32>>) -> i32 {
        // 按结束时间排序
        courses.sort_by_key(|c| c[1]);

        let mut pq: BinaryHeap<i32> = BinaryHeap::new(); // 大顶堆
        let mut start: i32 = 0; // 当前已完成课程的时间总和

        for c in courses.iter() {
            let t = c[0];
            let end = c[1];
            start += t; // 加入当前课程所需时间
            pq.push(t);

            while start > end {
                // 总时长超过结束时间：移除时长最大的课程
                start -= pq.pop().unwrap();
            }
        }

        pq.len() as i32
    }
}
