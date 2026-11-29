// 621. Task Scheduler
use std::collections::HashMap;

impl Solution {
    pub fn least_interval(tasks: Vec<char>, n: i32) -> i32 {
        // 统计每个任务出现的次数并排序
        let mut c: HashMap<char, i32> = HashMap::new();
        for &t in &tasks {
            *c.entry(t).or_insert(0) += 1;
        }
        let mut cnt: Vec<i32> = c.values().copied().collect();
        cnt.sort_unstable();

        // 计算最大频率的任务的数量，并计算初始空闲槽数
        let max_freq = *cnt.last().unwrap();
        let mut idles = (max_freq - 1) * n;

        // 减去最小间隔中可以利用的最大空闲时间
        for i in 0..cnt.len() - 1 {
            idles -= cnt[i].min(max_freq - 1);
        }

        // 返回需要的空闲时间单位数量，考虑边界情况
        if idles > 0 {
            idles + tasks.len() as i32
        } else {
            tasks.len() as i32
        }
    }
}
