// 636. Exclusive Time of Functions
impl Solution {
    // 用栈维护正在运行的任务，记录开始时间与已累计子任务时间。
    pub fn exclusive_time(n: i32, logs: Vec<String>) -> Vec<i32> {
        let mut res = vec![0i32; n as usize];
        let mut stack: Vec<(i32, i32)> = Vec::new(); // (start_time, prev_exec_time)
        for log in &logs {
            let info: Vec<&str> = log.split(':').collect();
            let id: usize = info[0].parse().unwrap();
            let time: i32 = info[2].parse().unwrap();
            if info[1] == "start" {
                stack.push((time, 0));
            } else {
                let (start_time, prev) = stack.pop().unwrap();
                let duration = time - start_time + 1;
                res[id] += duration - prev;
                if let Some(top) = stack.last_mut() {
                    top.1 += duration;
                }
            }
        }
        res
    }
}
